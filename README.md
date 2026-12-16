# Space Invaders & Taito 8080 Arcade Emulator (1978–1979)

[![Language](https://img.shields.io/badge/Language-English%20%7C%20Portugu%C3%AAs-blue.svg)](#space-invaders--taito-8080-arcade-emulator-19781979)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENCE.md)

[English](#english) | [Português (Brasil)](#português-brasil)

---

<a name="english"></a>
## English

A multi-game emulator for the classic **Taito / Midway Intel 8080 Arcade Platform (1978–1979)**, developed in **C** using the **SDL2** library.

### 🕹️ Overview

This project faithfully recreates in software the original Taito / Midway 8080 arcade hardware architecture, supporting multiple classic games through a modular **Game Driver** and **ZIP ROM Manager** architecture:

* **Intel 8080 CPU (`src/cpu8080.c` / `src/cpu8080.h`)**:
  * Emulates the 8-bit registers (`A, B, C, D, E, H, L`), Stack Pointer (`SP`), Program Counter (`PC`), and status flags (`Zero, Sign, Parity, Carry`).
  * 64 KB mapped memory space (`0x0000–0x1FFF` base ROM, `0x2000–0x23FF` Work RAM, `0x2400–0x3FFF` 7 KB Video RAM, `0x4000–0x4FFF` Expansion ROM).
  * Accurate instruction cycle counts synchronized to the 2.0 MHz CPU clock, with pending interrupt latch (`RST 1` at mid-screen and `RST 2` at VBLANK) at a rock-solid 60 FPS.
* **Game Driver & ZIP ROM Manager (`src/game_driver.c`, `src/rom_manager.c`, `src/miniz.c`)**:
  * Loads ROMs **exclusively from MAME-compatible `.zip` archives** inside the `rom/` folder directly into memory (no manual extraction required).
  * Automatic **CRC32 checksum validation** (IEEE 802.3 polynomial) for every individual EPROM chip.
  * Per-game hardware abstraction supporting custom I/O port callbacks and dedicated arcade color maps.
* **I/O & Dedicated Shift Register (`src/io.c` / `src/io.h`)**:
  * Emulates the hardware *Fujitsu MB14241 Dedicated Shift Register* chip (`OUT 0x02`, `OUT 0x04`, `IN 0x03`).
  * Supports classic 2-way controls (Left/Right/Fire), **4-way directional movement + Turbo** (for *Space Chaser*), Coin insertion, and both **1 Player and 2 Players** modes.
  * Isolates game-specific DIP switches and TILT sensors per driver.
* **Video Rendering & Per-Game Color Overlays (`src/video.c` / `src/video.h`)**:
  * Original rotated **224 × 256** vertical arcade resolution rendered at 60 FPS.
  * Dedicated color maps per game simulating authentic arcade overlays and color PROM regions.
  * Real-time switchable visual modes via <kbd>F2</kbd> (Arcade Color Overlay, Monochrome B&W, Green Phosphor CRT) and CRT Scanlines filter via <kbd>F3</kbd>.
* **Audio Subsystem & Low-Latency Mixer (`src/audio.c` / `src/audio.h`)**:
  * SDL2 audio streaming with < 30ms latency and an 8-channel real-time mixer.
  * 9 authentic arcade sound effects (`sounds/*.wav`) triggered via output ports `0x03` and `0x05`, with instant mute toggle via <kbd>M</kbd>.

---

### 👾 Supported Arcade Games (ZIP ROM Sets)

All ROMs must be placed as **`.zip` files** inside the `rom/` directory. The emulator validates each EPROM piece by filename, size, and CRC32 hash:

| Game Title | Driver ID | ZIP File | Memory Map | Gameplay & Features |
| :--- | :---: | :---: | :---: | :--- |
| **Space Invaders** *(Midway, 1978)* | `invaders` | `rom/invaders.zip` | `0x0000–0x1FFF` (8 KB) | Classic alien defense (`invaders.h`, `.g`, `.f`, `.e`). 1P & 2P modes. |
| **Space Invaders Part II** *(Taito, 1979)* | `invadpt2` | `rom/invadpt2.zip` | `0x0000–0x1FFF` + `0x4000–0x47FF` (10 KB) | Deluxe sequel (`pv01`–`pv05`) with splitting aliens, UFO reinforcements, and intermissions. |
| **Lunar Rescue** *(Taito, 1979)* | `lrescue` | `rom/lrescue.zip` | `0x0000–0x1FFF` + `0x4000–0x4FFF` (12 KB) | Navigate asteroid belts (`lrescue.1`–`.6`), land on platforms, rescue stranded astronauts, and dock back at the mothership. |
| **Space Chaser** *(Taito, 1979)* | `schaser` | `rom/schaser.zip` | `0x0000–0x1FFF` + `0x4000–0x47FF` (10 KB) | 4-directional maze chase (`rt13.bin`–`rt22.bin`) collecting dots while evading homing missiles using fuel-consuming Turbo. |

*(Additionally, the **8080 CPU Diagnostic** suite `cpudiag` is supported via the `-test` flag).*

---

### 📁 Directory Structure

```text
008-space-invaders-emulator/
├── CMakeLists.txt          # Universal CMake build system
├── build.bat               # Windows one-click CMake build helper
├── build.sh                # Linux / macOS one-click CMake build helper
├── LICENCE.md              # MIT License
├── Makefile                # Legacy Makefile for Linux / macOS (make)
├── makefile.bat            # Legacy Windows batch build script
├── makefile.ps1            # Legacy Windows PowerShell build script
├── README.md               # Project documentation (EN / PT-BR)
├── SDL2.dll                # SDL2 runtime library for Windows
├── setup.bat               # Windows one-click environment installer
├── setup.sh                # Linux one-click environment installer
├── rom/                    # Arcade ROM sets (must be in .zip format)
│   ├── invaders.zip        # Space Invaders (Midway 1978)
│   ├── invadpt2.zip        # Space Invaders Part II (Taito 1979)
│   ├── lrescue.zip         # Lunar Rescue (Taito 1979)
│   └── schaser.zip         # Space Chaser (Taito 1979)
├── sounds/                 # Authentic arcade sound samples (WAV)
│   ├── ufo.wav
│   ├── shot.wav
│   ├── player_die.wav
│   ├── invader_die.wav
│   ├── fleet1.wav to fleet4.wav
│   └── ufo_hit.wav
└── src/                    # C Source files
    ├── cpu8080.c / .h      # Intel 8080 CPU core
    ├── game_driver.c / .h  # Multi-game driver catalog, custom I/O & color maps
    ├── rom_manager.c / .h  # ZIP loader & CRC32 verifier
    ├── miniz.c / .h        # Embedded ZIP decompression library
    ├── io.c / .h           # Shift register & keyboard input mapping
    ├── video.c / .h        # SDL2 video renderer, overlays & scanlines
    ├── audio.c / .h        # SDL2 low-latency 8-channel audio mixer
    └── main.c              # Interactive CLI menu, CLI parser & 60 FPS loop
```

---

### ⚙️ Automated Setup (One-Click)

To install all dependencies (compilers, SDL2, VS Code configs) in a single command:

* **On Windows:** Double-click `setup.bat` or run `.\setup.bat` in terminal.
* **On Linux:** Run `chmod +x setup.sh && ./setup.sh` in terminal.

---

### 🔨 Build

#### ✅ Option 1 (Recommended): CMake — Universal

**Windows:**
```bat
.\build.bat
```

**Linux / macOS:**
```bash
chmod +x build.sh && ./build.sh
```

The executable and all required assets (`SDL2.dll`, `rom/`, `sounds/`) are automatically placed in the `build/` directory.

#### Option 2: Manual CMake Commands
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

### 🚀 How to Run & Select Games

#### 1. Interactive Terminal Menu (Default)
Run the emulator without arguments to open the **Interactive Game Selection Menu** in the terminal (it automatically scans `rom/*.zip` and shows `[OK]` for available games):

```powershell
# Windows
.\build\SpaceInvadersEmulator.exe

# Linux / macOS
./build/SpaceInvadersEmulator
```
Type `1`, `2`, `3`, or `4` (or press `Enter` for *Space Invaders*) and the SDL2 arcade window will launch immediately.

#### 2. Launching a Specific Game Directly via CLI (`-game`)
```powershell
# Space Invaders (Midway 1978)
.\build\SpaceInvadersEmulator.exe -game invaders

# Space Invaders Part II (Taito 1979)
.\build\SpaceInvadersEmulator.exe -game invadpt2

# Lunar Rescue (Taito 1979)
.\build\SpaceInvadersEmulator.exe -game lrescue

# Space Chaser (Taito 1979)
.\build\SpaceInvadersEmulator.exe -game schaser
```

#### 3. Passing a Custom ZIP Path & Other CLI Flags
```powershell
# Load a specific .zip ROM file directly
.\build\SpaceInvadersEmulator.exe rom\lrescue.zip

# List all supported game drivers and expected ZIP filenames
.\build\SpaceInvadersEmulator.exe -list

# Display help and usage instructions
.\build\SpaceInvadersEmulator.exe -help

# Run the 8080 CPU Diagnostic (CPUDIAG) suite
.\build\SpaceInvadersEmulator.exe -test
```

---

### 🎮 Controls

| Key | Action |
| :--- | :--- |
| <kbd>Enter</kbd> or <kbd>C</kbd> | Insert Coin (Credit) |
| <kbd>1</kbd> | 1 Player Start |
| <kbd>2</kbd> | 2 Players Start |
| <kbd>←</kbd> or <kbd>A</kbd> | Move Left (All games) |
| <kbd>→</kbd> or <kbd>D</kbd> | Move Right (All games) |
| <kbd>↑</kbd> or <kbd>W</kbd> | Move Up (*Space Chaser*) |
| <kbd>↓</kbd> or <kbd>S</kbd> | Move Down (*Space Chaser*) |
| <kbd>Space</kbd> | Fire Cannon / Retro-Thruster (*Lunar Rescue*) / Turbo Boost (*Space Chaser*) |
| <kbd>F2</kbd> | Cycle Color Mode (Game Arcade Overlay / B&W / Green Phosphor CRT) |
| <kbd>F3</kbd> | Toggle CRT Scanlines Filter |
| <kbd>M</kbd> | Toggle Audio Mute |
| <kbd>ESC</kbd> | Quit Emulator |

---

<br/>

<a name="português-brasil"></a>
## Português (Brasil)

Um emulador multi-jogos da clássica plataforma arcade **Taito / Midway Intel 8080 (1978–1979)**, desenvolvido em linguagem **C** utilizando a biblioteca multimídia **SDL2**.

### 🕹️ Sobre o Projeto

O projeto recria fielmente em software a arquitetura de hardware das máquinas de fliperama Taito / Midway baseadas no processador Intel 8080, suportando múltiplos jogos clássicos por meio de uma arquitetura modular de **Game Drivers** e **Gerenciador de ROMs em ZIP**:

* **CPU Intel 8080 (`src/cpu8080.c` / `src/cpu8080.h`)**:
  * Emulação completa dos registradores de 8 bits (`A, B, C, D, E, H, L`), Stack Pointer (`SP`), Program Counter (`PC`) e flags de status (`Zero, Sign, Parity, Carry`).
  * Espaço de memória mapeado de 64 KB (`0x0000–0x1FFF` ROM base, `0x2000–0x23FF` RAM de trabalho, `0x2400–0x3FFF` 7 KB de Video RAM, `0x4000–0x4FFF` ROM de expansão).
  * Contagem exata de ciclos sincronizada ao clock de 2.0 MHz e latch de interrupções pendentes (`RST 1` no meio da tela e `RST 2` no VBLANK) a exatos 60 FPS.
* **Arquitetura de Drivers & Carregador de ROMs em ZIP (`src/game_driver.c`, `src/rom_manager.c`, `src/miniz.c`)**:
  * Carrega as ROMs **exclusivamente a partir de arquivos compactados `.zip`** (padrão MAME) localizados na pasta `rom/`, extraindo os chips diretamente em memória RAM sem precisar descompactar arquivos no disco.
  * Validação automática de integridade via **CRC32** (polinômio IEEE 802.3) para cada chip EPROM individual.
  * Abstração de hardware por jogo com callbacks dedicados de I/O e mapas de cores exclusivos.
* **Hardware de I/O e Shift Register (`src/io.c` / `src/io.h`)**:
  * Emulação do chip dedicado de deslocamento de bits (*Fujitsu MB14241 Dedicated Shift Register* nas portas `OUT 0x02`, `OUT 0x04` e `IN 0x03`).
  * Suporte completo a controles de 2 direções (Esquerda/Direita/Tiro), **4 direções + Turbo** (para *Space Chaser*), inserção de créditos e modos para **1 Jogador e 2 Jogadores**.
  * Isolamento de chaves DIP e sensores de TILT específicos de cada placa.
* **Renderização de Vídeo & Mapas de Cores por Jogo (`src/video.c` / `src/video.h`)**:
  * Resolução vertical original de **224 × 256** pixels renderizada a 60 FPS constantes.
  * Mapas de cores dedicados por jogo simulando os overlays originais de gabinete e regiões de PROM de cor.
  * Modos visuais alternáveis em tempo real via <kbd>F2</kbd> (Color Overlay do Jogo, Monocromático P&B, Verde Fósforo CRT) e filtro de Scanlines CRT via <kbd>F3</kbd>.
* **Subsistema de Áudio & Mixer de Baixa Latência (`src/audio.c` / `src/audio.h`)**:
  * Streaming de áudio SDL2 com latência inferior a 30 ms e mixer de 8 canais simultâneos.
  * 9 efeitos sonoros autênticos de arcade (`sounds/*.wav`) disparados pelas portas `0x03` e `0x05`, com atalho de Mute instantâneo via <kbd>M</kbd>.

---

### 👾 Jogos Implementados (ROMs em Formato `.zip`)

Todas as ROMs devem estar compactadas em formato **`.zip`** dentro da pasta `rom/`. O emulador valida automaticamente o nome, o tamanho em bytes e o hash CRC32 de cada peça:

| Jogo | ID do Driver | Arquivo ZIP Obrigatório | Mapa de Memória | Descrição e Recursos |
| :--- | :---: | :---: | :---: | :--- |
| **Space Invaders** *(Midway, 1978)* | `invaders` | `rom/invaders.zip` | `0x0000–0x1FFF` (8 KB) | O clássico original (`invaders.h`, `.g`, `.f`, `.e`). Suporte a 1 e 2 jogadores. |
| **Space Invaders Part II** *(Taito, 1979)* | `invadpt2` | `rom/invadpt2.zip` | `0x0000–0x1FFF` + `0x4000–0x47FF` (10 KB) | Sequência oficial (`pv01`–`pv05`) com naves que se dividem, reforço de UFOs e cenas de intervalo (*intermissions*). |
| **Lunar Rescue** *(Taito, 1979)* | `lrescue` | `rom/lrescue.zip` | `0x0000–0x1FFF` + `0x4000–0x4FFF` (12 KB) | Atravesse o cinturão de asteroides (`lrescue.1`–`.6`), pouse na plataforma com o retropropulsor, resgate os astronautas e retorne à nave-mãe. |
| **Space Chaser** *(Taito, 1979)* | `schaser` | `rom/schaser.zip` | `0x0000–0x1FFF` + `0x4000–0x47FF` (10 KB) | Perseguição em labirinto em 4 direções (`rt13.bin`–`rt22.bin`): colete os pontos fugindo dos mísseis teleguiados e gerenciando o combustível do Turbo. |

*(Além dos 4 jogos acima, a suíte de diagnóstico de hardware **8080 CPU Diagnostic** `cpudiag` está disponível via flag `-test`).*

---

### 📁 Estrutura de Arquivos

```text
008-space-invaders-emulator/
├── CMakeLists.txt          # Sistema de build CMake universal
├── build.bat               # Script de build CMake para Windows (1 clique)
├── build.sh                # Script de build CMake para Linux / macOS (1 clique)
├── LICENCE.md              # Licença MIT
├── Makefile                # Makefile legado para Linux / macOS (make)
├── makefile.bat            # Script legado de compilação no Windows
├── makefile.ps1            # Script legado de compilação via PowerShell
├── README.md               # Documentação completa (EN / PT-BR)
├── SDL2.dll                # Biblioteca dinâmica da SDL2 para Windows
├── setup.bat               # Instalador automatizado de ambiente para Windows
├── setup.sh                # Instalador automatizado de ambiente para Linux
├── rom/                    # Pacotes de ROMs de arcade (obrigatoriamente em .zip)
│   ├── invaders.zip        # Space Invaders (Midway 1978)
│   ├── invadpt2.zip        # Space Invaders Part II (Taito 1979)
│   ├── lrescue.zip         # Lunar Rescue (Taito 1979)
│   └── schaser.zip         # Space Chaser (Taito 1979)
├── sounds/                 # Banco de efeitos sonoros WAV originais
│   ├── ufo.wav
│   ├── shot.wav
│   ├── player_die.wav
│   ├── invader_die.wav
│   ├── fleet1.wav a fleet4.wav
│   └── ufo_hit.wav
└── src/                    # Código-fonte em C
    ├── cpu8080.c / .h      # Núcleo do processador Intel 8080
    ├── game_driver.c / .h  # Catálogo de drivers, I/O customizado e mapas de cor
    ├── rom_manager.c / .h  # Carregador de arquivos .zip e validador CRC32
    ├── miniz.c / .h        # Biblioteca embarcada de descompactação ZIP em memória
    ├── io.c / .h           # Shift register e mapeamento de controles do teclado
    ├── video.c / .h        # Renderizador SDL2, overlays de cores e scanlines
    ├── audio.c / .h        # Mixer SDL2 de baixa latência (8 canais)
    └── main.c              # Menu interativo, parser de CLI e loop principal a 60 FPS
```

---

### ⚙️ Instalação Automatizada (1 Clique)

Para instalar todas as dependências (compilador, SDL2, configurações do VS Code) automaticamente:

* **No Windows:** Dê duplo clique no arquivo `setup.bat` ou execute `.\setup.bat` no terminal.
* **No Linux:** Execute `chmod +x setup.sh && ./setup.sh` no terminal.

---

### 🔨 Compilação

#### ✅ Opção 1 (Recomendada): CMake — Universal

**Windows:**
```bat
.\build.bat
```

**Linux / macOS:**
```bash
chmod +x build.sh && ./build.sh
```

O executável e todos os recursos necessários (`SDL2.dll`, `rom/`, `sounds/`) são copiados automaticamente para a pasta `build/`.

#### Opção 2: Comandos CMake Manuais
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

### 🚀 Como Executar e Escolher os Jogos

#### 1. Menu Interativo no Terminal (Padrão)
Ao executar o emulador sem parâmetros, ele exibe o **Menu Interativo de Seleção de Jogos** no terminal (verificando automaticamente quais arquivos `.zip` estão presentes na pasta `rom/` com o status `[OK]`):

```powershell
# No Windows
.\build\SpaceInvadersEmulator.exe

# No Linux / macOS
./build/SpaceInvadersEmulator
```
Basta digitar o número do jogo desejado (`1`, `2`, `3` ou `4`, ou pressionar `Enter` para o *Space Invaders*) e a janela gráfica SDL2 abrirá em seguida.

#### 2. Iniciar um Jogo Diretamente via Linha de Comando (`-game`)
```powershell
# Space Invaders (Midway 1978)
.\build\SpaceInvadersEmulator.exe -game invaders

# Space Invaders Part II (Taito 1979)
.\build\SpaceInvadersEmulator.exe -game invadpt2

# Lunar Rescue (Taito 1979)
.\build\SpaceInvadersEmulator.exe -game lrescue

# Space Chaser (Taito 1979)
.\build\SpaceInvadersEmulator.exe -game schaser
```

#### 3. Carregar um Arquivo ZIP Específico e Outras Opções
```powershell
# Carregar diretamente um arquivo .zip específico
.\build\SpaceInvadersEmulator.exe rom\lrescue.zip

# Listar todos os drivers de jogos suportados no catálogo
.\build\SpaceInvadersEmulator.exe -list

# Exibir ajuda e opções de linha de comando
.\build\SpaceInvadersEmulator.exe -help

# Executar a suíte de diagnóstico da CPU 8080 (CPUDIAG)
.\build\SpaceInvadersEmulator.exe -test
```

---

### 🎮 Controles

| Tecla | Ação |
| :--- | :--- |
| <kbd>Enter</kbd> ou <kbd>C</kbd> | Inserir Moeda / Crédito (*Insert Coin*) |
| <kbd>1</kbd> | Iniciar Partida — 1 Jogador (*1 Player Start*) |
| <kbd>2</kbd> | Iniciar Partida — 2 Jogadores (*2 Players Start*) |
| <kbd>←</kbd> ou <kbd>A</kbd> | Mover para a Esquerda (Todos os jogos) |
| <kbd>→</kbd> ou <kbd>D</kbd> | Mover para a Direita (Todos os jogos) |
| <kbd>↑</kbd> ou <kbd>W</kbd> | Mover para Cima (*Space Chaser*) |
| <kbd>↓</kbd> ou <kbd>S</kbd> | Mover para Baixo (*Space Chaser*) |
| <kbd>Espaço</kbd> | Atirar / Retropropulsor (*Lunar Rescue*) / Turbo (*Space Chaser*) |
| <kbd>F2</kbd> | Alternar Paleta de Cores (Overlay do Jogo / P&B / Verde Fósforo CRT) |
| <kbd>F3</kbd> | Ligar/Desligar Filtro de Scanlines CRT |
| <kbd>M</kbd> | Ligar/Desligar Áudio (Mute) |
| <kbd>ESC</kbd> | Fechar o Emulador |