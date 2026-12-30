#include "../game/script_objects.h"
#include "../game/scene2d.h"
typedef unsigned short u16;

int func_02023c34(ScriptBackground *background) {
    int index = background->layer;
    int value = background->priority;

    switch (index) {
    case 0:
        REG_BG0CNT = (REG_BG0CNT & ~3) | value;
        break;
    case 1:
        REG_BG1CNT = (REG_BG1CNT & ~3) | value;
        break;
    case 2:
        REG_BG2CNT = (REG_BG2CNT & ~3) | value;
        break;
    case 3:
        REG_BG3CNT = (REG_BG3CNT & ~3) | value;
        break;
    case 4:
        REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | value;
        break;
    case 5:
        REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | value;
        break;
    case 6:
        REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | value;
        break;
    case 7:
        REG_DB_BG3CNT = (REG_DB_BG3CNT & ~3) | value;
        break;
    }
    return 1;
}
