# Sprint 07 — Menu Interativo no Terminal (CLI) e Conexão dos Callbacks do `GameDriver`

## Status: CONCLUÍDA

## Objetivo
Exibir um menu interativo no terminal quando o emulador for iniciado sem argumentos (`argc == 1`) e conectar os callbacks de hardware do `GameDriver` (`color_map`, `io_in`, `io_out`) aos subsistemas de vídeo e I/O, corrigindo o formato de cores para `RGBA8888`.

## Arquivos no Escopo (RESTRITO)
1. `src/io.h`
2. `src/io.c`
3. `src/video.h`
4. `src/video.c`
5. `src/game_driver.c`
6. `src/main.c`

## Especificação Técnica das Alterações

### 1. `src/io.h` e `src/io.c`
- Em `src/io.h`, na `typedef struct InputOutput`, adicionar dois ponteiros opcionais:
  ```c
  uint8_t (*custom_io_in)(InputOutput *io, uint8_t port);
  void    (*custom_io_out)(InputOutput *io, uint8_t port, uint8_t value);
  ```
- Em `src/io.c`:
  - Em `init_io(InputOutput *io)`, inicializar `io->custom_io_in = NULL;` e `io->custom_io_out = NULL;`.
  - No início de `io_in(InputOutput *io, uint8_t port)`, se `io->custom_io_in != NULL`, retornar `io->custom_io_in(io, port);`.
  - No início de `io_out(InputOutput *io, uint8_t port, uint8_t value)`, se `io->custom_io_out != NULL`, chamar `io->custom_io_out(io, port, value); return;`.

### 2. `src/video.h` e `src/video.c`
- Em `src/video.h`, na `typedef struct Display`, adicionar:
  ```c
  uint32_t (*color_map)(int x, int y, uint8_t bit);
  ```
- Em `src/video.c`:
  - Em `init_video(Display *display)`, inicializar `display->color_map = NULL;`.
  - Em `atualizar_video()`, quando `pixel_ativo` for verdadeiro:
    - Se `display->modo_cor == COLOR_MODE_OVERLAY && display->color_map != NULL`, obter `cor = display->color_map(x, y, 1);`.
    - Caso contrário, usar `cor = obter_cor_pixel(y, display->modo_cor);`.

### 3. `src/game_driver.c`
- Corrigir os valores de retorno das funções `color_invaders`, `color_invadpt2` e `color_lrescue` para o formato `SDL_PIXELFORMAT_RGBA8888` (`0xRRGGBBAA`, com Alpha `0xFF` no byte menos significativo, idêntico ao usado em `video.c`):
  - `color_invaders`:
    - `if (!bit) return 0x000000FFu;`
    - `if (y < 32) return 0xE62626FFu;` (vermelho)
    - `if (y >= 184) return 0x26E626FFu;` (verde)
    - `return 0xFFFFFFFFu;` (branco)
  - `color_invadpt2`:
    - `if (!bit) return 0x000000FFu;`
    - `if (y < 32) return 0xE62626FFu;` (vermelho)
    - `if (y < 64) return 0xFF9926FFu;` (laranja/amarelo)
    - `if (y >= 184) return 0x26E626FFu;` (verde)
    - `return 0x26FFFFFFu;` (ciano)
  - `color_lrescue`:
    - `if (!bit) return 0x000000FFu;`
    - `if (y < 32) return 0xE62626FFu;` (vermelho)
    - `if (y < 64) return 0xFFFF26FFu;` (amarelo)
    - `if (y >= 184) return 0x26E626FFu;` (verde)
    - `return 0x26FFFFFFu;` (ciano)

### 4. `src/main.c`
- Criar uma função `static const GameDriver *selecionar_jogo_menu_cli(void)` que:
  - Obtém a lista de drivers com `listar_drivers_disponiveis(&lista)`.
  - Exibe um cabeçalho limpo no terminal (`=== ARCADE EMULATOR 1978 - SELECIONE O JOGO ===`) e numera de `1` a `k` todos os drivers onde `lista[i]->cpudiag_mode == 0`, mostrando `[N] Nome Completo (Ano) [rom/<id>.zip]`.
  - Lê uma linha via `fgets(buf, sizeof(buf), stdin)`. Se o usuário apertar apenas Enter ou digitar um valor fora do intervalo, seleciona a opção `1` (`invaders`).
  - Retorna o `const GameDriver *` escolhido.
- Em `main(int argc, char *argv[])`:
  - Se `argc == 1`, chamar `driver = selecionar_jogo_menu_cli();` para definir o `driver` antes da resolução automática de `caminho_rom`.
  - Se `argc > 1`, manter exatamente a lógica atual de CLI (`-game`, `-test`, `-list`, `-help`, `<caminho.zip>`), sem exibir o menu interativo.
  - Após `init_io(&io);`, conectar:
    ```c
    io.custom_io_in  = driver->io_in;
    io.custom_io_out = driver->io_out;
    ```
  - Após `init_video(&display);`, conectar:
    ```c
    display.color_map = driver->color_map;
    ```

## Critérios de Aceite e Testes
1. Compilar no Windows executando `.\build.bat` sem erros.
2. Executar `.\build\SpaceInvadersEmulator.exe` sem argumentos deve exibir o menu numerado no terminal e iniciar o jogo escolhido.
3. Executar `.\build\SpaceInvadersEmulator.exe -game invaders` deve pular o menu e abrir o jogo diretamente com as cores corretas (`RGBA8888`).