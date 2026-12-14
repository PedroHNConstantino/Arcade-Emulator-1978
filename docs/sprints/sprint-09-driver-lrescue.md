# Sprint 09 — Ativação do `lrescue.zip` (Lunar Rescue)

## Status: CONCLUÍDA

## Objetivo
Corrigir o identificador do driver de `"lrescu"` para `"lrescue"` (compatibilizando com `rom/lrescue.zip`), mapear os chips `lrescue.5` e `lrescue.6` em `0x4000` e `0x4800` (fora da RAM/VRAM), atualizar os hashes CRC32 reais do pacote `rom/lrescue.zip` e refinar o mapa de cores `RGBA8888` do Lunar Rescue.

## Arquivos no Escopo (RESTRITO)
1. `src/game_driver.c`

## Especificação Técnica das Alterações

### 1. Atualizar `ROMSET_LRESCU` para `ROMSET_LRESCUE` em `src/game_driver.c`
Substituir a definição de `ROMSET_LRESCU` por:
```c
/* Lunar Rescue — Taito 1979 (12 KB: 0x0000-0x1FFF e 0x4000-0x4FFF) */
static const RomSetDefinition ROMSET_LRESCUE = {
    .id_jogo   = "lrescue",
    .titulo    = "Lunar Rescue (Taito 1979)",
    .num_pecas = 6,
    .pecas = {
        { "lrescue.1", 0x0000, 2048, 0x2BBC4778u },
        { "lrescue.2", 0x0800, 2048, 0x49E79706u },
        { "lrescue.3", 0x1000, 2048, 0x1AC969BEu },
        { "lrescue.4", 0x1800, 2048, 0x782FEE3Cu },
        { "lrescue.5", 0x4000, 2048, 0x58FDE8BCu },
        { "lrescue.6", 0x4800, 2048, 0xBFB0F65Du }
    }
};
```

### 2. Atualizar `color_map_lrescu` para `color_map_lrescue` em `src/game_driver.c`
Substituir `color_map_lrescu` por:
```c
/* Color map do Lunar Rescue (faixas RGBA8888 de gabinete/PROM) */
static uint32_t color_map_lrescue(int x, int y, uint8_t pixel_ativo) {
    (void)x;
    if (!pixel_ativo) return 0x000000FFu;
    if (y < 32)       return 0xE62626FFu; /* vermelho (placar / nave-mae) */
    if (y < 64)       return 0xFFFF26FFu; /* amarelo (setor superior) */
    if (y >= 184)     return 0x26E626FFu; /* verde (plataformas de pouso / base) */
    return 0x26FFFFFFu;                   /* ciano (cinturao de asteroides / nave) */
}
```

### 3. Atualizar a entrada do Lunar Rescue em `DRIVERS[]`
Na tabela `DRIVERS[]`, atualizar a entrada do Lunar Rescue para:
```c
    {
        .id            = "lrescue",
        .nome_completo = "Lunar Rescue (Taito 1979)",
        .ano           = "1979",
        .fabricante    = "Taito",
        .romset        = &ROMSET_LRESCUE,
        .init_hardware = init_hw_default,
        .io_in         = NULL,
        .io_out        = NULL,
        .color_map     = color_map_lrescue,
        .cpudiag_mode  = 0
    },
```

## Critérios de Aceite e Testes
1. Compilar com `.\build.bat` sem erros ou warnings em `src/game_driver.c`.
2. Selecionar a opção `3` no menu interativo (ou executar `.\build\SpaceInvadersEmulator.exe -game lrescue`) deve abrir `rom/lrescue.zip` sem erros de arquivo ou avisos de CRC32 e iniciar o jogo Lunar Rescue.