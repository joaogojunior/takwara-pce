#ifdef LIBRETRO


#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <windows.h>
#include "Config.h"
#include "CDROM.h"
extern void LIBRETRO_SetSaveDir(const char* dir);

#include <string.h>
#include "TypeDefs.h"
#include "libretro.h"

// Declaracoes externas do core do Ootake
extern BOOL    APP_Init(int argc, char** argv);
extern void    LIBRETRO_Deinit();
extern void    APP_RunEmulator(BOOL bRun);
extern void    MAINBOARD_AdvanceFrame();
extern void    MAINBOARD_Reset();
extern BOOL    MAINBOARD_SaveState(FILE* fp);
extern BOOL    MAINBOARD_LoadState(FILE* fp);
extern Uint32* MAINBOARD_GetScreenBuf();
extern Sint32  MAINBOARD_GetTvWidth();
extern Sint32 MAINBOARD_GetLineTvWidth(Sint32 line);
extern Uint8* MAINBOARD_GetBackupRam();
extern void    APU_LibretroMixAudio(Sint16* pOutStereoBuf, Sint32 nSamples);
extern void    LIBRETRO_SetSystemDir(const char* dir);
extern void    JOYPAD_UseSixButton(BOOL bSixButton);
extern BOOL    JOYPAD_GetConnectSixButton();
extern void    VDC_SetAutoPerformSpriteLimit(BOOL bPerform);
extern void    INPUT_LibretroSetPadState(
	int port, BOOL up, BOOL down, BOOL left, BOOL right,
	BOOL btn1, BOOL btn2, BOOL sel, BOOL run,
	BOOL btn3, BOOL btn4, BOOL btn5, BOOL btn6);

// Tabela global de cores definida em Screen.cpp
extern Uint32  _GammaTBL[0xFFFFFF + 1];

// Tipos de controle customizados no menu Controls do RetroArch
#define RETRO_DEVICE_PCE_2BUTTON RETRO_DEVICE_SUBCLASS(RETRO_DEVICE_JOYPAD, 0)
#define RETRO_DEVICE_PCE_6BUTTON RETRO_DEVICE_SUBCLASS(RETRO_DEVICE_JOYPAD, 1)

// Callbacks do RetroArch
static retro_environment_t         environ_cb = NULL;
static retro_video_refresh_t       video_cb = NULL;
static retro_audio_sample_t        audio_cb = NULL;
static retro_audio_sample_batch_t  audio_batch_cb = NULL;
static retro_input_poll_t          input_poll_cb = NULL;
static retro_input_state_t         input_state_cb = NULL;

static Sint16   s_AudioFrameBuf[1024 * 2];
#define OOTAKE_MAX_WIDTH   544
#define OOTAKE_MAX_HEIGHT  240
static Uint32 s_VideoFrameBuf[OOTAKE_MAX_WIDTH * OOTAKE_MAX_HEIGHT]; static double   s_SampleAccum = 0.0;
static size_t   s_SerializeSize = 0;
static unsigned s_FrameCounter = 0;

// Configuracoes do Core Options (Quick Menu -> Options)
static int      s_PadMode = 0;        // 0 = Auto, 1 = Force 6-Button, 2 = Force 2-Button
static int      s_TurboInterval = 2;  // Alterna a cada N frames (2 = 30Hz, 4 = 15Hz, 6 = 10Hz)
static bool     s_SpriteLimit = false;
static unsigned s_PortDevice[5] = {
	RETRO_DEVICE_JOYPAD, RETRO_DEVICE_JOYPAD, RETRO_DEVICE_JOYPAD, RETRO_DEVICE_JOYPAD, RETRO_DEVICE_JOYPAD
};

#define OOTAKE_STATE_MAX_SIZE (4 * 1024 * 1024)

static void update_core_variables(bool firstTime)
{
	struct retro_variable var = { 0 };

	var.key = "ootake_pad_mode";
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
	{
		if (strcmp(var.value, "6button") == 0)
		{
			s_PadMode = 1;
			JOYPAD_UseSixButton(TRUE);
		}
		else if (strcmp(var.value, "2button") == 0)
		{
			s_PadMode = 2;
			JOYPAD_UseSixButton(FALSE);
		}
		else
		{
			s_PadMode = 0;
		}
	}

	var.key = "ootake_sprite_limit";
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
	{
		if (strcmp(var.value, "enabled") == 0)
		{
			s_SpriteLimit = true;
			VDC_SetAutoPerformSpriteLimit(TRUE);
		}
		else if (strcmp(var.value, "disabled") == 0)
		{
			s_SpriteLimit = false;
			VDC_SetAutoPerformSpriteLimit(FALSE);
		}
		// Em "auto", preserva o ajuste especifico por jogo aplicado pelo CDROM.cpp / MainBoard.cpp
	}

	var.key = "ootake_fast_cd";
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
	{
		BOOL bFastCD = (strcmp(var.value, "enabled") == 0) ? TRUE : FALSE;
		CDROM_SetFastCD(bFastCD);
		CONFIG_Set("[APP DEVICE] FastCD", &bFastCD, sizeof(bFastCD));
	}

	var.key = "ootake_fast_seek";
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
	{
		BOOL bFastSeek = (strcmp(var.value, "enabled") == 0) ? TRUE : FALSE;
		CDROM_SetFastSeek(bFastSeek);
		CONFIG_Set("[APP DEVICE] FastSeek", &bFastSeek, sizeof(bFastSeek));
	}

	var.key = "ootake_turbo_speed";
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value)
	{
		if (strcmp(var.value, "low") == 0)
			s_TurboInterval = 6;
		else if (strcmp(var.value, "medium") == 0)
			s_TurboInterval = 4;
		else
			s_TurboInterval = 2;
	}
}


void retro_set_environment(retro_environment_t cb)
{
	environ_cb = cb;

	// Registra as opcoes no Quick Menu -> Options do RetroArch
	static const struct retro_variable vars[] = {
		{ "ootake_pad_mode", "Controller Pad Mode; auto|6button|2button" },
		{ "ootake_sprite_limit", "Sprite Limit (16 per scanline); auto|enabled|disabled" },
		{ "ootake_fast_cd", "CD-ROM Fast Read (FastCD); enabled|disabled" },
		{ "ootake_fast_seek", "CD-ROM Fast Seek; enabled|disabled" },
		{ "ootake_turbo_speed", "Turbo Button Speed; high|medium|low" },
		{ NULL, NULL },
	};
	cb(RETRO_ENVIRONMENT_SET_VARIABLES, (void*)vars);


	// Registra os tipos de controle selecionaveis em Quick Menu -> Controls -> Port Device Type
	static const struct retro_controller_description pce_controllers[] = {
		{ "PCE Joypad (Auto / 2-Button + Turbo)", RETRO_DEVICE_PCE_2BUTTON },
		{ "Avenue Pad 6 (6-Button)", RETRO_DEVICE_PCE_6BUTTON },
		{ NULL, 0 }
	};
	static const struct retro_controller_info ports[] = {
		{ pce_controllers, 2 },
		{ pce_controllers, 2 },
		{ pce_controllers, 2 },
		{ pce_controllers, 2 },
		{ pce_controllers, 2 },
		{ NULL, 0 }
	};
	cb(RETRO_ENVIRONMENT_SET_CONTROLLER_INFO, (void*)ports);
}

void retro_set_video_refresh(retro_video_refresh_t cb) { video_cb = cb; }
void retro_set_audio_sample(retro_audio_sample_t cb) { audio_cb = cb; }
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { audio_batch_cb = cb; }
void retro_set_input_poll(retro_input_poll_t cb) { input_poll_cb = cb; }
void retro_set_input_state(retro_input_state_t cb) { input_state_cb = cb; }

unsigned retro_api_version(void) { return RETRO_API_VERSION; }

void retro_get_system_info(struct retro_system_info* info)
{
	memset(info, 0, sizeof(*info));
	info->library_name = "Takwara-PCE";
	info->library_version = "1.0.1 (based on Ootake 3.07)";
	info->need_fullpath = true;
	info->valid_extensions = "pce|cue|sgx|chd";
}

void retro_get_system_av_info(struct retro_system_av_info* info)
{
	memset(info, 0, sizeof(*info));
	info->timing.fps = 59.826105;
	info->timing.sample_rate = 44100.0;
	info->geometry.base_width = 256;
	info->geometry.base_height = 224;
	info->geometry.max_width = 544;
	info->geometry.max_height = 240;
	info->geometry.aspect_ratio = 4.0f / 3.0f;
}

void retro_init(void)
{
	const char* sysDir = NULL;
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY, &sysDir) && sysDir)
	{
		LIBRETRO_SetSystemDir(sysDir);
	}

	const char* saveDir = NULL;
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY, &saveDir) && saveDir)
	{
		LIBRETRO_SetSaveDir(saveDir);
	}

	// Preenche _GammaTBL expandindo cada canal de 3 bits (0..7) para 8 bits (0..255)
	for (int b3 = 0; b3 < 8; b3++)
	{
		Uint32 b8 = (Uint32)((b3 * 255) / 7);
		for (int g3 = 0; g3 < 8; g3++)
		{
			Uint32 g8 = (Uint32)((g3 * 255) / 7);
			for (int r3 = 0; r3 < 8; r3++)
			{
				Uint32 r8 = (Uint32)((r3 * 255) / 7);
				Uint32 idx = (b3 << 16) | (g3 << 8) | r3;
				_GammaTBL[idx] = 0xFF000000 | (r8 << 16) | (g8 << 8) | b8;
			}
		}
	}

	s_SampleAccum = 0.0;
	s_SerializeSize = 0;
	s_FrameCounter = 0;
}

void retro_deinit(void)
{
	LIBRETRO_Deinit();
}

void retro_set_controller_port_device(unsigned port, unsigned device)
{
	if (port < 5)
	{
		s_PortDevice[port] = device;
		if (port == 0)
		{
			if (device == RETRO_DEVICE_PCE_6BUTTON)
			{
				s_PadMode = 1;
				JOYPAD_UseSixButton(TRUE);
			}
			else if (device == RETRO_DEVICE_PCE_2BUTTON)
			{
				s_PadMode = 2;
				JOYPAD_UseSixButton(FALSE);
			}
		}
	}
}

void retro_reset(void)
{
	MAINBOARD_Reset();
	if (s_PadMode == 1)
		JOYPAD_UseSixButton(TRUE);
	else if (s_PadMode == 2)
		JOYPAD_UseSixButton(FALSE);
}

bool retro_load_game(const struct retro_game_info* game)
{
	if (!game || !game->path)
		return false;

	// Define os nomes reais dos botoes do PC Engine no menu Controls do RetroArch (Players 1 a 5)
	static const struct retro_input_descriptor desc[] = {
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT,   "D-Pad Left" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP,     "D-Pad Up" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN,   "D-Pad Down" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT,  "D-Pad Right" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A,      "Button I" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B,      "Button II" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_X,      "Button III / Turbo I" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_Y,      "Button IV / Turbo II" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L,      "Button V (6-Btn)" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_R,      "Button VI (6-Btn)" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" },
		{ 0, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START,  "Run" },

		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT,   "D-Pad Left" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP,     "D-Pad Up" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN,   "D-Pad Down" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT,  "D-Pad Right" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A,      "Button I" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B,      "Button II" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_X,      "Button III / Turbo I" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_Y,      "Button IV / Turbo II" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L,      "Button V (6-Btn)" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_R,      "Button VI (6-Btn)" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" },
		{ 1, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START,  "Run" },

		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT,   "D-Pad Left" },
		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP,     "D-Pad Up" },
		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN,   "D-Pad Down" },
		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT,  "D-Pad Right" },
		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A,      "Button I" },
		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B,      "Button II" },
		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" },
		{ 2, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START,  "Run" },

		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT,   "D-Pad Left" },
		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP,     "D-Pad Up" },
		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN,   "D-Pad Down" },
		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT,  "D-Pad Right" },
		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A,      "Button I" },
		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B,      "Button II" },
		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" },
		{ 3, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START,  "Run" },

		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT,   "D-Pad Left" },
		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP,     "D-Pad Up" },
		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN,   "D-Pad Down" },
		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT,  "D-Pad Right" },
		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A,      "Button I" },
		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B,      "Button II" },
		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" },
		{ 4, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START,  "Run" },
		{ 0 }
	};
	environ_cb(RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS, (void*)desc);

	enum retro_pixel_format fmt = RETRO_PIXEL_FORMAT_XRGB8888;
	if (!environ_cb(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &fmt))
		return false;

	char exeFake[MAX_PATH + 1];
	GetModuleFileNameA(NULL, exeFake, MAX_PATH);

	char gamePath[MAX_PATH + 1];
	strcpy(gamePath, game->path);

	char* argv[] = { exeFake, gamePath };

	if (!APP_Init(2, argv))
		return false;

	update_core_variables(true);
	APP_RunEmulator(TRUE);

	s_SampleAccum = 0.0;
	s_SerializeSize = 0;
	s_FrameCounter = 0;
	return true;
}

bool retro_load_game_special(unsigned game_type, const struct retro_game_info* info, size_t num_info)
{
	return false;
}

void retro_unload_game(void)
{
	LIBRETRO_Deinit();
}

unsigned retro_get_region(void)
{
	return RETRO_REGION_NTSC;
}

void retro_run(void)
{
	bool updated = false;
	if (environ_cb && environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE, &updated) && updated)
	{
		update_core_variables(false);
	}

	if (input_poll_cb)
		input_poll_cb();

	s_FrameCounter++;
	MAINBOARD_AdvanceFrame();

	Uint32* pScreen = MAINBOARD_GetScreenBuf();
	if (pScreen && video_cb)
	{
		Sint32 maxWidth = 256;
		for (int y = 0; y < 224; y++)
		{
			Sint32 lw = MAINBOARD_GetLineTvWidth(16 + y);
			if (lw > 512) lw = 512;
			if (lw > maxWidth)
				maxWidth = lw;
		}

		for (int y = 0; y < 224; y++)
		{
			Sint32 lw = MAINBOARD_GetLineTvWidth(16 + y);
			if (lw <= 0) lw = 256;
			if (lw > 512) lw = 512;

			Uint32* pSrcRow = pScreen + ((16 + y) * 512);
			Uint32* pDstRow = s_VideoFrameBuf + (y * 512);

			if (lw == maxWidth)
			{
				for (int x = 0; x < maxWidth; x++)
					pDstRow[x] = _GammaTBL[pSrcRow[x] & 0x070707];
			}
			else
			{
				for (int x = 0; x < maxWidth; x++)
				{
					int srcX = (x * lw) / maxWidth;
					pDstRow[x] = _GammaTBL[pSrcRow[srcX] & 0x070707];
				}
			}
		}

		video_cb(s_VideoFrameBuf, (unsigned)maxWidth, 224, 512 * sizeof(Uint32));
	}

	if (audio_batch_cb)
	{
		s_SampleAccum += 44100.0 / 59.826105;
		Sint32 nSamples = (Sint32)s_SampleAccum;
		s_SampleAccum -= (double)nSamples;
		if (nSamples > 1024) nSamples = 1024;

		APU_LibretroMixAudio(s_AudioFrameBuf, nSamples);
		audio_batch_cb(s_AudioFrameBuf, nSamples);
	}
}


// ============================================================================
// Save States, Load States e Rewind
// ============================================================================
static FILE* open_temp_state_file()
{
	char tempDir[MAX_PATH + 1];
	char tempFile[MAX_PATH + 1];
	if (GetTempPathA(MAX_PATH, tempDir) == 0)
		return NULL;
	if (GetTempFileNameA(tempDir, "oot", 0, tempFile) == 0)
		return NULL;
	return fopen(tempFile, "w+bD");
}

size_t retro_serialize_size(void)
{
	if (s_SerializeSize > 0)
		return s_SerializeSize;

	FILE* fp = open_temp_state_file();
	if (!fp)
		return OOTAKE_STATE_MAX_SIZE;

	if (MAINBOARD_SaveState(fp))
	{
		long sz = ftell(fp);
		if (sz > 0)
			s_SerializeSize = (size_t)sz + 65536;
	}
	fclose(fp);

	if (s_SerializeSize == 0)
		s_SerializeSize = OOTAKE_STATE_MAX_SIZE;

	return s_SerializeSize;
}

bool retro_serialize(void* data, size_t size)
{
	if (!data || size == 0)
		return false;

	FILE* fp = open_temp_state_file();
	if (!fp)
		return false;

	if (!MAINBOARD_SaveState(fp))
	{
		fclose(fp);
		return false;
	}

	long written = ftell(fp);
	if (written <= 0 || (size_t)written > size)
	{
		fclose(fp);
		return false;
	}

	memset(data, 0, size);
	fseek(fp, 0, SEEK_SET);
	size_t readBytes = fread(data, 1, (size_t)written, fp);
	fclose(fp);

	return (readBytes == (size_t)written);
}

bool retro_unserialize(const void* data, size_t size)
{
	if (!data || size == 0)
		return false;

	FILE* fp = open_temp_state_file();
	if (!fp)
		return false;

	if (fwrite(data, 1, size, fp) != size)
	{
		fclose(fp);
		return false;
	}

	fseek(fp, 0, SEEK_SET);
	BOOL ok = MAINBOARD_LoadState(fp);
	fclose(fp);

	return (ok != FALSE);
}

// ============================================================================
// Save RAM / BRAM (2 KB -> arquivos .srm)
// ============================================================================
void* retro_get_memory_data(unsigned id)
{
	if (id == RETRO_MEMORY_SAVE_RAM)
		return MAINBOARD_GetBackupRam();
	return NULL;
}

size_t retro_get_memory_size(unsigned id)
{
	if (id == RETRO_MEMORY_SAVE_RAM && MAINBOARD_GetBackupRam() != NULL)
		return 0x800;
	return 0;
}

void retro_cheat_reset(void) {}
void retro_cheat_set(unsigned index, bool enabled, const char* code) {}

// ============================================================================
// Controles (Players 1 a 5 - Suporte completo a 2 Botoes + Turbo e 6 Botoes)
// ============================================================================
void LIBRETRO_PollInputs()
{
	if (!input_poll_cb || !input_state_cb)
		return;

	BOOL isSixBtn = JOYPAD_GetConnectSixButton();
	BOOL turboPulse = ((s_FrameCounter / s_TurboInterval) % 2) == 0;

	for (unsigned retroPort = 0; retroPort < 5; retroPort++)
	{
		unsigned dev = s_PortDevice[retroPort];
		if (dev == RETRO_DEVICE_NONE)
			continue;

		BOOL up = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP) != 0;
		BOOL down = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN) != 0;
		BOOL left = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT) != 0;
		BOOL right = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT) != 0;

		BOOL rawA = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A) != 0;
		BOOL rawB = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B) != 0;
		BOOL rawX = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_X) != 0;
		BOOL rawY = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_Y) != 0;
		BOOL rawL = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_L) != 0;
		BOOL rawR = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_R) != 0;

		BOOL sel = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT) != 0;
		BOOL run = input_state_cb(retroPort, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START) != 0;

		BOOL btn1 = rawA;
		BOOL btn2 = rawB;
		BOOL btn3 = FALSE;
		BOOL btn4 = FALSE;
		BOOL btn5 = FALSE;
		BOOL btn6 = FALSE;

		if (isSixBtn)
		{
			btn3 = rawX;
			btn4 = rawY;
			btn5 = rawL;
			btn6 = rawR;
		}
		else
		{
			if (rawX && turboPulse) btn1 = TRUE;
			if (rawY && turboPulse) btn2 = TRUE;
		}

		INPUT_LibretroSetPadState(
			retroPort + 1,
			up, down, left, right,
			btn1, btn2, sel, run,
			btn3, btn4, btn5, btn6);
	}
}

#endif