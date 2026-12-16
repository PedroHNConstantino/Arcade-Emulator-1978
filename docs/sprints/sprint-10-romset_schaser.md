# SPRINT — Suporte Completo ao Space Chaser (schaser) e Mapeamento Direcional de 4 Vias

## Objetivo
Corrigir o `ROMSET_SCHASER` com as 10 ROMs reais (`rt13.bin` a `rt22.bin` de 1024 bytes cada, mapeadas em `0x0000-0x1FFF` e `0x4000-0x47FF`), implementar o mapeamento de controles de 4 direções + Turbo específico do hardware Taito *Space Chaser* (`port_schaser` e `io_in_schaser`) e adicionar `color_map_schaser`, mantendo 100% de compatibilidade com os jogos existentes e os testes CTest.

## Regras Estritas (Economia de Créditos)
1. **NÃO** execute diagnósticos exploratórios longos nem altere arquivos fora da lista abaixo.
2. Modifique **APENAS**:
   - `src/io.h`
   - `src/io.c`
   - `src/game_driver.c`
   - Arquivos em `tests/` caso alguma asserção unitária valide `num_pecas` de `schaser`.

---

## Passo 1 — Atualizar `src/io.h`
Na `struct InputOutput`, adicione o campo `uint8_t port_schaser;` logo abaixo de `uint8_t port2;`:

```c
    uint8_t port1; // Porta 0x01: Moeda, P1 Start, Tiro, Esquerda, Direita
    uint8_t port2; // Porta 0x02: P2 Start, Tiro, Esquerda, Direita, Vidas
    uint8_t port_schaser; // Porta 0x01 dedicada ao Space Chaser (4 direcoes, Turbo, Start, Coin)
```

---

## Passo 2 — Atualizar `src/io.c`
1. Em `init_io(InputOutput *io)`, inicialize:
```c
    io->port_schaser = 0x00;
```

2. Em `tratar_teclado(InputOutput *io, uint32_t key, int pressionado)`, atualize o `switch (key)` para suportar também `SDLK_2`, `SDLK_UP`, `SDLK_DOWN`, `SDLK_w`, `SDLK_a`, `SDLK_s`, `SDLK_d` e popular `io->port_schaser` conforme o hardware real do *Space Chaser*:
```c
void tratar_teclado(InputOutput *io, uint32_t key, int pressionado) {
    switch (key) {
        case SDLK_c: // 'C' ou 'ENTER' -> Inserir Moeda (Bit 0 em port1; Bit 7 em port_schaser)
        case SDLK_RETURN:
            if (pressionado) {
                io->port1 |= 0x01;
                io->port_schaser |= 0x80;
            } else {
                io->port1 &= ~0x01;
                io->port_schaser &= ~0x80;
            }
            break;

        case SDLK_1: // '1' -> 1 Player Start (Bit 2 em port1; Bit 6 em port_schaser)
            if (pressionado) {
                io->port1 |= 0x04;
                io->port_schaser |= 0x40;
            } else {
                io->port1 &= ~0x04;
                io->port_schaser &= ~0x40;
            }
            break;

        case SDLK_2: // '2' -> 2 Players Start (Bit 1 em port1; Bit 5 em port_schaser)
            if (pressionado) {
                io->port1 |= 0x02;
                io->port_schaser |= 0x20;
            } else {
                io->port1 &= ~0x02;
                io->port_schaser &= ~0x20;
            }
            break;

        case SDLK_SPACE: // 'Espaco' -> Tiro / Turbo (Bit 4 em port1, port2 e port_schaser)
            if (pressionado) {
                io->port1 |= 0x10;
                io->port2 |= 0x10;
                io->port_schaser |= 0x10;
            } else {
                io->port1 &= ~0x10;
                io->port2 &= ~0x10;
                io->port_schaser &= ~0x10;
            }
            break;

        case SDLK_UP: // 'Seta Cima' ou 'W' -> Cima no Space Chaser (Bit 0 de port_schaser)
        case SDLK_w:
            if (pressionado) io->port_schaser |= 0x01; else io->port_schaser &= ~0x01;
            break;

        case SDLK_DOWN: // 'Seta Baixo' ou 'S' -> Baixo no Space Chaser (Bit 2 de port_schaser)
        case SDLK_s:
            if (pressionado) io->port_schaser |= 0x04; else io->port_schaser &= ~0x04;
            break;

        case SDLK_LEFT: // 'Seta Esquerda' ou 'A' -> Esquerda (Bit 5 em port1/port2; Bit 1 em port_schaser)
        case SDLK_a:
            if (pressionado) {
                io->port1 |= 0x20;
                io->port2 |= 0x20;
                io->port_schaser |= 0x02;
            } else {
                io->port1 &= ~0x20;
                io->port2 &= ~0x20;
                io->port_schaser &= ~0x02;
            }
            break;

        case SDLK_RIGHT: // 'Seta Direita' ou 'D' -> Direita (Bit 6 em port1/port2; Bit 3 em port_schaser)
        case SDLK_d:
            if (pressionado) {
                io->port1 |= 0x40;
                io->port2 |= 0x40;
                io->port_schaser |= 0x08;
            } else {
                io->port1 &= ~0x40;
                io->port2 &= ~0x40;
                io->port_schaser &= ~0x08;
            }
            break;
    }
}
```

---

## Passo 3 — Atualizar `src/game_driver.c`
1. Substitua a definição de `ROMSET_SCHASER` pelas 10 peças reais de 1024 bytes do dump MAME (`rt13.bin` a `rt22.bin`):
```c
/* Space Chaser — Taito 1979 (10 KB: 0x0000-0x1FFF e 0x4000-0x47FF) */
static const RomSetDefinition ROMSET_SCHASER = {
    .id_jogo   = "schaser",
    .titulo    = "Space Chaser (Taito 1979)",
    .num_pecas = 10,
    .pecas = {
        { "rt13.bin", 0x0000, 1024, 0x0DFBDE68u },
        { "rt14.bin", 0x0400, 1024, 0x5A508A25u },
        { "rt15.bin", 0x0800, 1024, 0x2AC43A93u },
        { "rt16.bin", 0x0C00, 1024, 0xF5583AFCu },
        { "rt17.bin", 0x1000, 1024, 0x51CF1155u },
        { "rt18.bin", 0x1400, 1024, 0x3F0FC73Au },
        { "rt19.bin", 0x1800, 1024, 0xB66EA369u },
        { "rt20.bin", 0x1C00, 1024, 0xE3A7466Au },
        { "rt21.bin", 0x4000, 1024, 0xB368AC98u },
        { "rt22.bin", 0x4400, 1024, 0x6E060DFBu }
    }
};
```

2. Adicione o mapa de cores `color_map_schaser` logo após `color_map_lrescue`:
```c
/* Color map do Space Chaser (Taito 1979) */
static uint32_t color_map_schaser(int x, int y, uint8_t pixel_ativo) {
    (void)x;
    if (!pixel_ativo) return 0x000000FFu;
    if (y < 32)       return 0xE62626FFu; /* vermelho (placar / topo) */
    if (y >= 224)     return 0xFFFF26FFu; /* amarelo (combustivel / base) */
    return 0x26FFFFFFu;                   /* ciano (labirinto / veiculos) */
}
```

3. Adicione o callback `io_in_schaser` na seção de Callbacks de I/O:
```c
/* Callback de leitura de portas exclusivo do Space Chaser */
static uint8_t io_in_schaser(InputOutput *io, uint8_t port) {
    switch (port) {
        case 0:
            return io->port_schaser & 0x1Fu; /* Controles P2 */
        case 1:
            return io->port_schaser;         /* Controles P1, Start e Moeda */
        case 2:
            return io->port2;                /* DIP switches e Tilt */
        case 3: {
            uint16_t res = io->shift_register >> (8 - io->shift_offset);
            return (uint8_t)(res & 0xFFu);
        }
        default:
            return 0x00u;
    }
}
```

4. No registro `DRIVERS[]`, atualize a entrada de `"schaser"` para usar:
   - `.io_in = io_in_schaser`
   - `.color_map = color_map_schaser`

---

## Passo 4 — Build e Testes
1. Compile o projeto com `.\build.bat`.
2. Execute `ctest --test-dir build --output-on-failure` (ajustando eventuais testes unitários se checarem `num_pecas == 4` de `schaser` para `10`).
3. Não execute `git commit` nem `git tag`.