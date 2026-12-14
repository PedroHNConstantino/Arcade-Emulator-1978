# STATUS DO PROJETO — Arcade Emulator 1978 (Taito 8080)

> **INSTRUÇÃO PARA AGENTES DE IA (ANTIGRAVITY):**
> Leia APENAS este arquivo e o documento da Sprint ativa em `docs/sprints/`.
> NÃO leia `docs/archive/` nem varra arquivos `.c` fora do escopo da Sprint ativa para economizar tokens.

## 1. O Que Já Foi Implementado (Sprints 01 a 04 - Concluídas)
- **CPU Intel 8080 (`src/cpu8080.c/.h`):** Emulação de instruções, flags, ciclos e interrupções (`RST 1` / `RST 2`).
- **Vídeo (`src/video.c/.h`):** Renderização SDL2 256x224 (rotacionado 90°), VRAM em `0x2400-0x3FFF` e suporte a overlay de cores.
- **Áudio & I/O (`src/audio.c/.h`, `src/io.c/.h`):** Shift register hardware (portas 2, 4) e disparo de efeitos sonoros WAV via SDL2_mixer/SDL_Audio.
- **Build System (`CMakeLists.txt`):** Build multiplataforma (Windows/Linux) e suite de testes com `ctest`.

## 2. Estado Atual do Repositório (`rom/`)
A pasta `rom/` (copiada para `build/rom/`) contém EXCLUSIVAMENTE pacotes compactados `.zip`:
1. `invaders.zip` (Space Invaders - Base 8KB: `0x0000-0x1FFF`)
2. `invadpt2.zip` (Space Invaders Part II - 10KB: `0x0000-0x1FFF` + `0x4000-0x47FF`)
3. `lrescue.zip` (Lunar Rescue - 12KB: `0x0000-0x1FFF` + `0x4000-0x4FFF`)
4. `schaser.zip` (Space Chaser - 12KB + Color RAM)

## 3. Roadmap de Micro-Sprints Ativas
- [x] **Sprint 05:** Higienização documental, `STATUS.md` e sincronização de `.zip` na pasta `rom/`.
- [ ] **Sprint 06:** Leitor `.zip` nativo em memória e remoção de suporte a ROMs descompactadas (`.h/.g/.f/.e`).
- [ ] **Sprint 07:** Menu CLI (Terminal) para seleção de jogos e estrutura base `GameProfile`.
- [ ] **Sprint 08:** Driver `invadpt2.zip` (Space Invaders Part II).
- [ ] **Sprint 09:** Driver `lrescue.zip` (Lunar Rescue).
- [ ] **Sprint 10:** Driver `schaser.zip` (Space Chaser).

## 4. Regras de Ouro para Implementação
1. **Escopo Estrito:** Altere apenas os arquivos listados na especificação da Sprint ativa.
2. **Proibido ROM Descompactada:** Todo carregamento deve ocorrer em memória a partir de `rom/<game>.zip`.
3. **Interface de Escolha:** Seleção de ROM deve ser via **Terminal (CLI)** antes de inicializar a janela SDL2.
4. **Validação:** Ao final de cada Sprint, `cmake --build build` e `ctest --test-dir build --output-on-failure` devem passar 100%.
