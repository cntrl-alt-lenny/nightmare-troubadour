#include "../game/scene2d.h"
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xac];
    int unkAC;
    int unkB0;
    char padB4[0x14];
    short unkC8;
    short unkCA;
    char padCC[2];
    u16 active : 1;
    u16 unkCE_1 : 1;
    u16 unkCE_2 : 14;
} ScriptBackground;

int func_02024474(ScriptBackground *background) {
    int x, y;

    if (!background->active) {
        return 1;
    }
    x = -(background->unkAC >> 4);
    y = -(background->unkB0 >> 4);
    switch (background->unkC8) {
    case 0:
        REG_BG0OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    case 1:
        REG_BG1OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    case 2:
        REG_BG2OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    case 3:
        REG_BG3OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    case 4:
        REG_DB_BG0OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    case 5:
        REG_DB_BG1OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    case 6:
        REG_DB_BG2OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    case 7:
        REG_DB_BG3OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
        break;
    }
    return 1;
}
