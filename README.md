# Takwara-PCE

**Takwara-PCE** is a modernized fork of the classic PC Engine / TurboGrafx-16 / SuperGrafx emulator **Ootake**, originally created by Kitao Nakamura.

The name **Takwara** comes from the Tupi-Guarani word for native Brazilian bamboo (*taquara*), honoring the meaning of the original Japanese name *Ootake* ("Great Bamboo") while reflecting the Brazilian authorship of this fork.

---

## Key Features & Enhancements

* **Native 64-bit (x64) & 32-bit (Win32) Support:** Updated codebase and build targets for modern Windows systems alongside legacy 32-bit builds.
* **CHD Disc Image Support:** Direct loading of `.chd` (Compressed Hunks of Data) images via [`libchdr`](https://github.com), without needing virtual CD drives.
* **Multi-track CUE/BIN & ISO/WAV Support:** Native parsing of standard Redump `.cue`/`.bin` multi-track sheets as well as legacy `.cue`/`.iso`/`.wav` rips.
* **Integrated ZIP Extraction:** Built-in archive handling powered by [`miniz`](https://github.com) for HuCard ROMs and System Card BIOS files.
* **Command-Line Launching:** Supports passing `.pce`, `.zip`, `.cue`, and `.chd` files directly via CLI arguments or drag-and-drop.
* **Standardized System Card Management:** Automatic handling of `syscard3.pce` (System Card v3.0), `SYSCARD1.pce` (v1.0), and `SYSCARD2.pce` (Games Express).
* **Libretro Core Target:** Includes build configuration support for Libretro frontends.

---

## Usage

### System Card BIOS (for CD-ROM games)
Place your System Card BIOS files in the same directory as `Takwara-PCE.exe` (or select them via the emulator's CD menu):
* `syscard3.pce` — Super CD-ROM² System v3.0 (Default)
* `SYSCARD1.pce` — CD-ROM² System v1.0 (Required for early titles such as *Altered Beast* or *Space Harrier*)
* `SYSCARD2.pce` — Games Express CD Card

### Command Line
```bash
Takwara-PCE.exe "path\(\to\game.\)chd"
Takwara-PCE.exe "path\(\to\game.\)cue"
Takwara-PCE.exe "path\(\to\rom.\)pce"
```

---

## Building from Source (Windows)

1. Open `Ootake.sln` in **Visual Studio 2022**.
2. Ensure the include and library paths for `libchdr` and `miniz` are configured for your target platform (`x64` or `Win32`).
3. Select your desired configuration (`Release` or `libretro`) and build the solution.

---

## Credits & License

* **Original Ootake Emulator:** Copyright (C) Kitao Nakamura ([Official Website](https://ouma.jp))
* **Takwara-PCE Fork & Modifications:** Copyright (C) 2026 João Guilherme
* **Third-Party Libraries:** `libchdr` (BSD-3-Clause) and `miniz` (MIT).

This project is licensed under the **GNU General Public License v2.0 (GPLv2)**. See the [LICENSE](LICENSE) file for details.
