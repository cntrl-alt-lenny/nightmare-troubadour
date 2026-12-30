#include "../game/scene2d.h"
#include "../game/vram_banks.h"
#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void GX_SetBankForSubOBJExtPltt(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[12];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[12] = banks;
    switch (banks) {
    case 0x100:
        REG_DB_DISPCNT |= 0x80000000;
        REG_VRAMCNT_I = 0x83;
        break;
    case 0:
        REG_DB_DISPCNT &= ~0x80000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
