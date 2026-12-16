#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "game_driver.h"

/* ════════════════════════════════════════════════════════════════════════════
 * ROMSET DEFINITIONS — Hashes CRC32 oficiais dos dumps autênticos
 * ════════════════════════════════════════════════════════════════════════════ */

/* Space Invaders — Midway 1978 (8 KB, 4 chips EPROM 2 KB cada) */
static const RomSetDefinition ROMSET_INVADERS = {
    .id_jogo   = "invaders",
    .titulo    = "Space Invaders (Midway 1978)",
    .num_pecas = 4,
    .pecas = {
        { "invaders.h", 0x0000, 2048, 0x734F5AD8u },
        { "invaders.g", 0x0800, 2048, 0x6BFACA4Au },
        { "invaders.f", 0x1000, 2048, 0x0CCEAD96u },
        { "invaders.e", 0x1800, 2048, 0x14E538B0u }
    }
};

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

/* CPUDIAG — Microcosm 1980 (diagnóstico de CPU 8080, carregado em 0x0100) */
static const RomSetDefinition ROMSET_CPUDIAG = {
    .id_jogo   = "cpudiag",
    .titulo    = "8080 CPU Diagnostic (Microcosm 1980)",
    .num_pecas = 1,
    .pecas = {
        { "cpudiag.bin", 0x0100, 1536, 0x00000000u }  /* CRC não-validado: é ROM de teste pública */
    }
};

/* ════════════════════════════════════════════════════════════════════════════
 * COLOR MAPS — Mapeamento de cores por coordenada Y (herança arcade)
 * ════════════════════════════════════════════════════════════════════════════ */

/* Color map padrão do Space Invaders (overlay de celofane do gabinete original) */
static uint32_t color_map_invaders(int x, int y, uint8_t pixel_ativo) {
    (void)x;
    if (!pixel_ativo) return 0x000000FFu;      /* preto */
    if (y < 32)       return 0xE62626FFu;      /* vermelho arcade (UFO / placar) */
    if (y < 64)       return 0xFFFFFFFFu;      /* branco (invasores superiores) */
    if (y > 184 && y < 240) return 0x26E626FFu;/* verde arcade (barricadas) */
    if (y >= 240)     return 0x26E626FFu;      /* verde arcade (canhão / solo) */
    return 0xFFFFFFFFu;                        /* branco (invasores centrais) */
}

/* Color map do Space Invaders Part II (Taito 1979) */
static uint32_t color_map_invadpt2(int x, int y, uint8_t pixel_ativo) {
    (void)x;
    if (!pixel_ativo) return 0x000000FFu;
    if (y < 32)       return 0xE62626FFu; /* vermelho (placar / UFO) */
    if (y < 64)       return 0xFF9926FFu; /* laranja/amarelo */
    if (y >= 184)     return 0x26E626FFu; /* verde (escudos / base) */
    return 0x26FFFFFFu;                   /* ciano (invasores) */
}

/* Color map do Lunar Rescue (faixas RGBA8888 de gabinete/PROM) */
static uint32_t color_map_lrescue(int x, int y, uint8_t pixel_ativo) {
    (void)x;
    if (!pixel_ativo) return 0x000000FFu;
    if (y < 32)       return 0xE62626FFu; /* vermelho (placar / nave-mae) */
    if (y < 64)       return 0xFFFF26FFu; /* amarelo (setor superior) */
    if (y >= 184)     return 0x26E626FFu; /* verde (plataformas de pouso / base) */
    return 0x26FFFFFFu;                   /* ciano (cinturao de asteroides / nave) */
}

/* Color map do Space Chaser (Taito 1979) */
static uint32_t color_map_schaser(int x, int y, uint8_t pixel_ativo) {
    (void)x;
    if (!pixel_ativo) return 0x000000FFu;
    if (y < 32)       return 0xE62626FFu; /* vermelho (placar / topo) */
    if (y >= 224)     return 0xFFFF26FFu; /* amarelo (combustivel / base) */
    return 0x26FFFFFFu;                   /* ciano (labirinto / veiculos) */
}

/* Color map genérico para jogos sem overlay especial */
static uint32_t color_map_white(int x, int y, uint8_t pixel_ativo) {
    (void)x; (void)y;
    return pixel_ativo ? 0xFFFFFFFFu : 0x000000FFu;
}

/* ════════════════════════════════════════════════════════════════════════════
 * CALLBACKS DE I/O
 * ════════════════════════════════════════════════════════════════════════════ */

/* init_hardware padrão: nenhuma customização necessária */
static void init_hw_default(State8080 *cpu, InputOutput *io) {
    (void)cpu; (void)io;
}

/* Callback de leitura de portas exclusivo do Space Chaser */
static uint8_t io_in_schaser(InputOutput *io, uint8_t port) {
    switch (port) {
        case 0:
            return io->port_schaser & 0x1Fu; /* Controles P2 */
        case 1:
            return io->port_schaser;         /* Controles P1, Start e Moeda */
        case 2:
            return io->port2 & 0x0Fu; /* DIP switches (isola bits 0x10/0x20/0x40 de P2 para nao acionar TILT no bit 0x20) */
        case 3: {
            uint16_t res = io->shift_register >> (8 - io->shift_offset);
            return (uint8_t)(res & 0xFFu);
        }
        default:
            return 0x00u;
    }
}

/* init_hardware do CPUDIAG: configura SP e PC conforme especificação da ROM */
static void init_hw_cpudiag(State8080 *cpu, InputOutput *io) {
    (void)io;
    /* CPUDIAG carrega em 0x0100; requer SP apontando para 0x6AD */
    cpu->pc = 0x0100;
    cpu->sp = 0x06AD;
    /* Injetar instrução JMP 0x0100 em 0x0000 para evitar execução de lixo */
    cpu->memory[0x0000] = 0xC3;
    cpu->memory[0x0001] = 0x00;
    cpu->memory[0x0002] = 0x01;
    /* Patch: redirecionar saída serial em 0x0005 — o driver intercepta via cpudiag_mode */
    cpu->memory[0x0005] = 0xD3; /* OUT 0x00 — instrução benigna no endereço de saída */
    cpu->memory[0x0006] = 0x00;
}

/* ════════════════════════════════════════════════════════════════════════════
 * REGISTRO GLOBAL DE DRIVERS
 * ════════════════════════════════════════════════════════════════════════════ */

static const GameDriver DRIVERS[] = {
    {
        .id            = "invaders",
        .nome_completo = "Space Invaders (Midway 1978)",
        .ano           = "1978",
        .fabricante    = "Midway",
        .romset        = &ROMSET_INVADERS,
        .init_hardware = init_hw_default,
        .io_in         = NULL,   /* usa io_in padrão de io.c */
        .io_out        = NULL,
        .color_map     = color_map_invaders,
        .cpudiag_mode  = 0
    },
    {
        .id            = "invadpt2",
        .nome_completo = "Space Invaders Part II (Taito 1979)",
        .ano           = "1979",
        .fabricante    = "Taito",
        .romset        = &ROMSET_INVADPT2,
        .init_hardware = init_hw_default,
        .io_in         = NULL,
        .io_out        = NULL,
        .color_map     = color_map_invadpt2,
        .cpudiag_mode  = 0
    },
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
    {
        .id            = "schaser",
        .nome_completo = "Space Chaser (Taito 1979)",
        .ano           = "1979",
        .fabricante    = "Taito",
        .romset        = &ROMSET_SCHASER,
        .init_hardware = init_hw_default,
        .io_in         = io_in_schaser,
        .io_out        = NULL,
        .color_map     = color_map_schaser,
        .cpudiag_mode  = 0
    },
    {
        .id            = "cpudiag",
        .nome_completo = "8080 CPU Diagnostic (Microcosm 1980)",
        .ano           = "1980",
        .fabricante    = "Microcosm",
        .romset        = &ROMSET_CPUDIAG,
        .init_hardware = init_hw_cpudiag,
        .io_in         = NULL,
        .io_out        = NULL,
        .color_map     = color_map_white,
        .cpudiag_mode  = 1
    }
};

#define NUM_DRIVERS ((int)(sizeof(DRIVERS) / sizeof(DRIVERS[0])))

/* ════════════════════════════════════════════════════════════════════════════
 * API PÚBLICA
 * ════════════════════════════════════════════════════════════════════════════ */

const GameDriver *obter_driver_por_id(const char *id) {
    if (!id) return NULL;
    for (int i = 0; i < NUM_DRIVERS; i++) {
        if (strcmp(DRIVERS[i].id, id) == 0) return &DRIVERS[i];
    }
    return NULL;
}

const GameDriver *detectar_driver_por_arquivo(const char *caminho) {
    if (!caminho) return NULL;

    /* Extrai basename: último '/' ou '\' */
    const char *base = caminho;
    for (const char *p = caminho; *p; p++) {
        if (*p == '/' || *p == '\\') base = p + 1;
    }

    /* Remove extensão .zip / .bin para obter o id candidato */
    char id_buf[64];
    strncpy(id_buf, base, sizeof(id_buf) - 1);
    id_buf[sizeof(id_buf) - 1] = '\0';
    char *ponto = strrchr(id_buf, '.');
    if (ponto) *ponto = '\0';

    /* Busca exata pelo id */
    const GameDriver *drv = obter_driver_por_id(id_buf);
    if (drv) return drv;

    /* Busca por prefixo (ex: "invaders_mw" → "invaders") */
    for (int i = 0; i < NUM_DRIVERS; i++) {
        if (strncmp(DRIVERS[i].id, id_buf, strlen(DRIVERS[i].id)) == 0) {
            return &DRIVERS[i];
        }
    }

    return NULL;
}

int listar_drivers_disponiveis(const GameDriver ***lista) {
    static const GameDriver *ptrs[NUM_DRIVERS + 1];
    for (int i = 0; i < NUM_DRIVERS; i++) ptrs[i] = &DRIVERS[i];
    ptrs[NUM_DRIVERS] = NULL;
    if (lista) *lista = ptrs;
    return NUM_DRIVERS;
}
