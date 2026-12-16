#include <stdio.h>
#include <SDL2/SDL.h>
#include "io.h"
#include "audio.h"

void init_io(InputOutput *io) {
    // O bit 3 da Porta 1 deve iniciar em 1 para indicar funcionamento normal
    io->port1 = 0x08; 
    io->port2 = 0x00;
    io->port_schaser = 0x00;
    io->shift_register = 0;
    io->shift_offset = 0;
    io->prev_port3 = 0;
    io->prev_port5 = 0;
    io->custom_io_in = NULL;
    io->custom_io_out = NULL;
}

uint8_t io_in(InputOutput *io, uint8_t port) {
    if (io->custom_io_in != NULL) {
        return io->custom_io_in(io, port);
    }
    switch (port) {
        case 1:
            return io->port1;
        case 2:
            return io->port2;
        case 3: {
            uint16_t res = io->shift_register >> (8 - io->shift_offset);
            return (uint8_t)(res & 0xFF);
        }
        default:
            return 0x00;
    }
}

void io_out(InputOutput *io, uint8_t port, uint8_t value) {
    if (io->custom_io_out != NULL) {
        io->custom_io_out(io, port, value);
        return;
    }
    switch (port) {
        case 2:
            io->shift_offset = value & 0x07;
            break;
        case 3:
            update_sound_port3(value, io->prev_port3);
            io->prev_port3 = value;
            break;
        case 4:
            io->shift_register = (io->shift_register >> 8) | ((uint16_t)value << 8);
            break;
        case 5:
            update_sound_port5(value, io->prev_port5);
            io->prev_port5 = value;
            break;
        default:
            break;
    }
}

// Mapeamento de Teclas -> Bits do Space Invaders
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
