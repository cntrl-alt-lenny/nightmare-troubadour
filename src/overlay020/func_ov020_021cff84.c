#include "game/ov020_command.h"

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    int unkF98;
    int unkF9C;
    int unkFA0;
} UnkDuel;

extern UnkDuel data_ov020_0228104c;

void func_ov020_021cff84(void) {
    u16 enabled = gOv020_CommandQueue.current.b;
    u16 bit = gOv020_CommandQueue.current.a;

    if (enabled != 0) {
        data_ov020_0228104c.unkF98 |= 1u << bit;
    } else {
        data_ov020_0228104c.unkF98 &= ~(1u << bit);
    }
    gOv020_CommandQueue.active = 0;
}
