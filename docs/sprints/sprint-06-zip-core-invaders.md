# Sprint 06 — Core ZIP Exclusivo e Ativação do `invaders.zip`

## Status: CONCLUÍDA

## Objetivo
Remover completamente a leitura de ROMs descompactadas em pasta e fazer o emulador carregar por padrão `rom/invaders.zip` (e `rom/<id>.zip` para qualquer driver selecionado).

## Arquivos no Escopo (RESTRITO)
1. `src/rom_manager.h`
2. `src/rom_manager.c`
3. `src/main.c`

## Especificação Técnica das Alterações

### 1. `src/rom_manager.h`
- Aumentar `#define MAX_ROM_PIECES` de `8` para `12` (preparando suporte futuro para jogos com até 10 chips de 1KB).
- Atualizar o comentário de `carregar_romset` indicando que aceita exclusivamente arquivos `.zip`.

### 2. `src/rom_manager.c`
- **Remover** a função `static int carregar_de_pasta(...)`.
- Na função `carregar_romset(State8080 *cpu, const RomSetDefinition *def, const char *caminho_ou_zip)`:
  - Validar se `termina_com(caminho_ou_zip, ".zip")`.
  - Caso NÃO termine com `.zip`, exibir `fprintf(stderr, "[ERRO] Formato invalido (%s). Apenas arquivos .zip sao suportados.\n", caminho_ou_zip);` e retornar `-1`.
  - Caso termine com `.zip`, chamar `carregar_de_zip(cpu, def, caminho_ou_zip)`.
- Em `carregar_de_zip()`:
  - Validar o CRC32 apenas quando `p->crc32_esperado != 0`:
    `if (p->crc32_esperado != 0 && crc != p->crc32_esperado)`

### 3. `src/main.c`
- Na resolução do caminho padrão da ROM (quando `caminho_rom == NULL`):
  - Construir automaticamente o caminho `char caminho_auto[256];` no formato `"rom/%s.zip", driver->id`.
  - Atribuir `caminho_rom = caminho_auto;`.
  - Dessa forma, rodar `./SpaceInvadersEmulator` sem argumentos carregará diretamente `rom/invaders.zip`.
- Atualizar os textos de `imprimir_ajuda()` para refletir que apenas arquivos `.zip` em `rom/<id>.zip` são utilizados.

## Critérios de Aceite e Testes
1. O build via CMake (`cmake -B build && cmake --build build`) deve compilar sem erros ou warnings (`-Wall -Wextra`).
2. Executar o binário sem argumentos deve carregar `rom/invaders.zip` em memória e abrir o jogo Space Invaders funcional.
3. Tentar passar uma pasta descompactada deve retornar erro claro informando que apenas `.zip` é suportado.