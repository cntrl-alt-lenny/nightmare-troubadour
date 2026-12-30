#include "../game/script_objects.h"
#include "../game/scene2d.h"
typedef unsigned short u16;
typedef unsigned int u32;

int func_020244bc(ScriptBackground *background) {
    int x, y;

    if (!background->active) {
        return 1;
    }
    x = -(background->pos.x >> 4);
    y = -(background->pos.y >> 4);
    switch (background->layer) {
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
