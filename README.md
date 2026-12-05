# Takwara-PCE

[![License: GPL v2](https://shields.io)](https://gnu.org)
[![Platform](https://shields.io)](https://github.com)
[![Core](https://shields.io)](https://github.com)

**Takwara-PCE** is a modern 64-bit fork and **Libretro / RetroArch core** of the classic high-accuracy emulator **Ootake** (PC Engine / TurboGrafx-16 / SuperGrafx / PC Engine CD-ROM²), originally created by Kitao Nakamura, featuring native support for `.chd` compression, `.zip` archives, and x64 architecture.

## Key Features and Improvements
* **Architecture:** Native 64-bit (x64) and 32-bit (Win32) support compared to legacy 32-bit Win32.
* **Libretro Core:** Includes `takwara_pce_libretro.dll` for RetroArch integration.
* **Compatibility:** Direct loading of compressed `.chd` images via `libchdr`, `.zip` ROMs via `miniz`, and full CLI/drag-and-drop support.

## Installation and Usage
* **RetroArch:** Place `takwara_pce_libretro.dll` in your `cores/` directory, add System Card BIOS files to `system/`, and load your `.pce`, `.sgx`, `.cue`, `.chd`, or `.zip` files.
* **Standalone (Windows):** Run via GUI, drag-and-drop, or command line:
  ```bash
  Takwara-PCE.exe "path\(\to\game.\)chd"
  ```

## System Card BIOS Requirements
Required BIOS files for CD-ROM² titles (`syscard3.pce`, `SYSCARD1.pce`, and `SYSCARD2.pce`) should be placed in the root folder or RetroArch `system/` directory. For full technical details on building from source, supported consoles, and licensing under the GNU General Public License v2.0 (GPLv2), please refer to the source repository.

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
