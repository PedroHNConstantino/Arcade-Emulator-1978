# Sprint 08 — Ativação do `invadpt2.zip` (Space Invaders Part II) e Limpeza da Lista de Drivers

## Status: CONCLUÍDA

## Objetivo
Corrigir o `ROMSET_INVADPT2` com os nomes de chips (`pv01` a `pv05`), endereços de memória (`pv05` em `0x4000`) e hashes CRC32 reais do pacote `rom/invadpt2.zip`, adicionar o mapa de cores próprio do Space Invaders Part II e remover o driver órfão `ballbomb` (deixando exatamente os 4 jogos correspondentes aos 4 arquivos `.zip` do projeto).

## Arquivos no Escopo (RESTRITO)
1. `src/game_driver.c`

## Especificação Técnica das Alterações

### 1. Atualizar `ROMSET_INVADPT2` em `src/game_driver.c`
Substituir a definição de `ROMSET_INVADPT2` por:
```c
/* Space Invaders Part II / Deluxe — Taito 1979 (10 KB: 0x0000-0x1FFF e 0x4000-0x47FF) */
static const RomSetDefinition ROMSET_INVADPT2 = {
    .id_jogo   = "invadpt2",
    .titulo    = "Space Invaders Part II (Taito 1979)",
    .num_pecas = 5,
    .pecas = {
        { "pv01", 0x0000, 2048, 0x7288A511u },
        { "pv02", 0x0800, 2048, 0x097DD8D5u },
        { "pv03", 0x1000, 2048, 0x1766337Eu },
        { "pv04", 0x1800, 2048, 0x8F0E62E0u },
        { "pv05", 0x4000, 2048, 0x19B505E9u }
    }
};
```

### 2. Criar `color_map_invadpt2` em `src/game_driver.c`
Adicionar função de mapeamento de cores RGBA8888 para o Space Invaders Part II e associá-la ao driver `"invadpt2"`:
```c
static uint32_t color_map_invadpt2(int x, int y, uint8_t pixel_ativo) {
    (void)x;
    if (!pixel_ativo) return 0x000000FFu;
    if (y < 32)       return 0xE62626FFu; /* vermelho (placar / UFO) */
    if (y < 64)       return 0xFF9926FFu; /* laranja/amarelo */
    if (y >= 184)     return 0x26E626FFu; /* verde (escudos / base) */
    return 0x26FFFFFFu;                   /* ciano (invasores) */
}
```
No registro do driver `"invadpt2"` dentro de `DRIVERS[]`, apontar `.color_map = color_map_invadpt2`.

### 3. Remover `ROMSET_BALLBOMB` e o driver `"ballbomb"` de `src/game_driver.c`
- Remover a constante estática `ROMSET_BALLBOMB` e a entrada `.id = "ballbomb"` do array `DRIVERS[]`, garantindo que o menu interativo apresente exatamente as 4 opções de jogos presentes em `rom/`.

## Critérios de Aceite e Testes
1. Compilar com `.\build.bat` sem erros ou warnings em `src/game_driver.c`.
2. O menu interativo deve exibir 4 opções numeradas (`[1]` a `[4]`).
3. Selecionar a opção `2` (ou rodar `.\build\SpaceInvadersEmulator.exe -game invadpt2`) deve carregar `rom/invadpt2.zip` sem erros de CRC32 e executar o jogo Space Invaders Part II normalmente.