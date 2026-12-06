## Visual Showcase & Accuracy Comparison

| **Takwara-PCE (Ootake)** — Title Screen | **Takwara-PCE (Ootake)** — Intro / Gameplay |
| :---: | :---: |
| ![Takwara-PCE Ootake Asuka 120% Maxima Title Screen](screenshots/Asuka%20120%25%20Maxima%20-%20Burning%20Fest.%20Maxima%20(JP)-takwara%20(ootake)%20title.png) | ![Takwara-PCE Ootake Asuka 120% Maxima Title Screen 2](screenshots/Asuka%20120%25%20Maxima%20-%20Burning%20Fest.%20Maxima%20(JP)-takwara%20(ootake)%20title2.png) |

*Takwara-PCE (Ootake v3.07 core) running Asuka 120% Maxima - Burning Fest. Maxima (JP) in RetroArch*

### Character Select Screen Comparison (Right-Edge Masking Accuracy)

Comparing rendering accuracy across Libretro PC Engine cores (highlighting Ootake v3.07 right-edge masking fixes):

| **Takwara-PCE (Ootake)** | **Beetle PCE (Mednafen)** | **Geargrafx** |
| :---: | :---: | :---: |
| ![Takwara-PCE Ootake Asuka 120% Maxima](screenshots/Asuka%20120%25%20Maxima%20-%20Burning%20Fest.%20Maxima%20(JP)-takwara%20(ootake).png) | ![Beetle PCE Mednafen Asuka 120% Maxima](screenshots/Asuka%20120%25%20Maxima%20-%20Burning%20Fest.%20Maxima%20(JP)-%20beetlepce%20(mednafen).png) | ![Geargrafx Asuka 120% Maxima](screenshots/Asuka%20120%25%20Maxima%20-%20Burning%20Fest.%20Maxima%20(JP)-%20geargrafx.png) |
| *✅ Accurate right-edge masking* | *Reference (Beetle PCE)* | *Reference (Geargrafx)* |

# Takwara-PCE

[![License: GPL v2](https://shields.io)](https://gnu.org)
[![Platform](https://shields.io)](https://github.com)
[![Core](https://shields.io)](https://github.com)

**Takwara-PCE** is a modern 64-bit fork and **Libretro / RetroArch core** of the classic high-accuracy emulator **Ootake** (PC Engine / TurboGrafx-16 / SuperGrafx / PC Engine CD-ROM²), originally created by Kitao Nakamura, featuring native `.chd` compression, `.zip` archives support, and x64 architecture.

> **About the Name:** *Takwara* comes from Tupi-Guarani (referring to native Brazilian bamboo, *taquara*), honoring the meaning of the original Japanese name *Ootake* ("Great Bamboo") while reflecting the Brazilian authorship of this fork.

---

## Key Features & Enhancements

| Feature | Legacy Ootake (Win32) | Takwara-PCE (Modernized) |
| :--- | :---: | :---: |
| **Architecture** | 32-bit (x86) only | **Native 64-bit (x64) and 32-bit (Win32)** |
| **Libretro / RetroArch Core** | ❌ No | **✅ Yes (`takwara_pce_libretro.dll`)** |
| **Compressed Disc Images (`.chd`)** | ❌ No (Requires virtual drive) | **✅ Direct loading via `libchdr`** |
| **Multi-track Redump (`.cue`/`.bin`)** | ⚠️ Limited | **✅ Full native parsing + `.iso`/`.wav`** |
| **Compressed ROMs (`.zip`)** | ⚠️ External DLL dependency | **✅ Built-in extraction via `miniz`** |
| **Command Line & Frontends** | ⚠️ Basic | **✅ Full CLI arguments & drag-and-drop** |

---

## Installation & Usage

### 1. RetroArch / Libretro Core Setup
Place `takwara_pce_libretro.dll` into your RetroArch `cores/` directory, add System Card BIOS files to `system/`, and load your `.pce`, `.sgx`, `.cue`, `.chd`, or `.zip` files from the [Releases](https://github.com) page.

### 2. Standalone Windows Emulator Setup
Run via GUI, drag-and-drop, or command line using the build from [Releases](https://github.com):

```bash
Takwara-PCE.exe "path\(\to\game.\)chd"
```

---

## System Card BIOS Requirements (PC Engine CD)

Required BIOS files for CD-ROM² titles (`syscard3.pce`, `SYSCARD1.pce`, and `SYSCARD2.pce`) should be placed in the root folder or RetroArch `system/` directory.

---

## Supported Formats & Systems

* **Consoles:** NEC PC Engine, TurboGrafx-16, PC Engine SuperGrafx, PC Engine CD-ROM², Super CD-ROM², Arcade CD-ROM².
* **File Extensions:** `.pce`, `.sgx`, `.chd`, `.cue` (`.bin` / `.iso` / `.wav`), `.zip`.

---

## Building from Source (Windows) & Credits

Clone the repository (`git clone https://github.com`), open `Ootake.sln` in **Visual Studio 2022** (with Desktop development with C++ workload), configure `libchdr` and `miniz` dependencies, and select either `Release` (`Takwara-PCE.exe`) or `libretro` (`takwara_pce_libretro.dll`) build configurations.

* **Original Ootake Emulator:** Copyright (C) Kitao Nakamura ([Official Website](http://ouma.jp))
* **Takwara-PCE Fork, x64 Port & Libretro Core:** Copyright (C) 2026 João Guilherme
* **Third-Party Libraries:** [`libchdr`](https://github.com) (BSD-3-Clause) and [`miniz`](https://github.com) (MIT). Licensed under the **GNU General Public License v2.0 (GPLv2)**.

-- EM PORTUGUES --
# Takwara-PCE

[![License: GPL v2](https://shields.io)](https://gnu.org)
[![Platform](https://shields.io)](https://github.com)
[![Core](https://shields.io)](https://github.com)

**Takwara-PCE** é um fork moderno de 64-bit e **core Libretro / RetroArch** do clássico emulador de alta precisão **Ootake** (PC Engine / TurboGrafx-16 / SuperGrafx / PC Engine CD-ROM²), criado originalmente por Kitao Nakamura.

Trazendo a emulação precisa de Ootake para sistemas modernos, o Takwara-PCE elimina limitações legadas introduzindo suporte nativo a **compressão `.chd`**, carregamento integrado de **arquivos `.zip`**, **arquitetura x64** e integração completa com **frontends Libretro**.

> **Sobre o Nome:** *Takwara* vem do tupi-guarani (referindo-se à taquara), homenageando o significado do nome original japonês *Ootake* ("Grande Bambu") e refletindo a autoria brasileira deste fork.

---

## Principais Recursos e Melhorias

| Recurso | Ootake Legado (Win32) | Takwara-PCE (Modernizado) |
| :--- | :---: | :---: |
| **Arquitetura** | Apenas 32-bit (x86) | **Nativa 64-bit (x64) e 32-bit (Win32)** |
| **Core Libretro / RetroArch** | ❌ Não | **✅ Sim (`takwara_pce_libretro.dll`)** |
| **Imagens de Disco Comprimidas (`.chd`)** | ❌ Não (Requer unidade virtual) | **✅ Carregamento direto via `libchdr`** |
| **Redump Multifaixa (`.cue`/`.bin`)** | ⚠️ Limitado | **✅ Parse nativo completo + `.iso`/`.wav`** |
| **ROMs Comprimidas (`.zip`)** | ⚠️ Dependência de DLL externa | **✅ Extração integrada via `miniz`** |
| **Linha de Comando e Frontends** | ⚠️ Básico | **✅ Argumentos CLI completos e arrastar e soltar** |

---

## Instalação e Uso

### 1. Configuração do Core RetroArch / Libretro
Para rodar o Takwara-PCE no RetroArch (Windows x64):

1. Baixe o arquivo `takwara_pce_libretro.dll` mais recente na página de [Releases](https://github.com).
2. Copie o `takwara_pce_libretro.dll` para o diretório `cores/` do seu RetroArch.
3. Insira os arquivos de BIOS System Card no diretório `system/` do RetroArch (necessário para jogos de CD-ROM²).
4. Carregue qualquer arquivo `.pce`, `.sgx`, `.cue`, `.chd` ou `.zip` usando o core **Takwara-PCE**.

### 2. Configuração do Emulador Standalone para Windows
1. Baixe a versão standalone para Windows x64 mais recente na página de [Releases](https://github.com).
2. Extraia o arquivo e coloque as BIOS do System Card no mesmo diretório do `Takwara-PCE.exe` (ou configure-as pelo menu de CD do emulador).
3. Inicie pela interface gráfica, arraste e solte o jogo no executável ou execute via Linha de Comando:

```bash
Takwara-PCE.exe "caminho\para\jogo.chd"
Takwara-PCE.exe "caminho\para\jogo.cue"
Takwara-PCE.exe "caminho\para\rom.pce"
Takwara-PCE.exe "caminho\para\rom.zip"
```

---

## Requisitos de BIOS System Card (PC Engine CD)

Para títulos do **PC Engine CD-ROM²**, **Super CD-ROM²** e **Arcade CD-ROM²**, coloque os arquivos de BIOS apropriados na pasta raiz (Standalone) ou na pasta `system/` (RetroArch):

* **`syscard3.pce`** — Super CD-ROM² System v3.0 *(Padrão recomendado para a maioria dos jogos de CD)*
* **`SYSCARD1.pce`** — CD-ROM² System v1.0 *(Necessário para títulos antigos, como Altered Beast ou Space Harrier)*
* **`SYSCARD2.pce`** — Games Express CD Card *(Necessário para lançamentos não licenciados da Games Express)*

---

## Formatos e Sistemas Suportados

* **Consoles:** NEC PC Engine, TurboGrafx-16, PC Engine SuperGrafx, PC Engine CD-ROM², Super CD-ROM², Arcade CD-ROM².
* **Extensões de Arquivo:** `.pce`, `.sgx`, `.chd`, `.cue` (`.bin` / `.iso` / `.wav`), `.zip`.

---

## Compilando a partir do Código Fonte (Windows)

### Pré-requisitos
* **Visual Studio 2022** (com a carga de trabalho de desenvolvimento para desktop com C++)
* Dependências incluídas/configuradas para `libchdr` e `miniz`

### Passos de Compilação
1. Clone o repositório:
   ```bash
   git clone https://github.com
   ```
2. Abra `Ootake.sln` no **Visual Studio 2022**.
3. Verifique se os caminhos de inclusão e bibliotecas para `libchdr` e `miniz` correspondem à plataforma de destino (`x64` ou `Win32`).
4. Selecione a configuração de compilação:
   * **`Release`** — Compila o emulador standalone para Windows (`Takwara-PCE.exe`).
   * **`libretro`** — Compila o core do RetroArch (`takwara_pce_libretro.dll`).
5. Compile a solução (`Ctrl + Shift + B`).

---

## Créditos e Licença

* **Emulador Ootake Original:** Copyright (C) Kitao Nakamura ([Site Oficial](http://ouma.jp))
* **Fork Takwara-PCE, Porta x64 e Core Libretro:** Copyright (C) 2026 João Guilherme
* **Bibliotecas de Terceiros:** [`libchdr`](https://github.com) (BSD-3-Clause) e [`miniz`](https://github.com) (MIT).

Este projeto é licenciado sob a **GNU General Public License v2.0 (GPLv2)**. Consulte o arquivo [LICENSE](LICENSE) para mais detalhes.
