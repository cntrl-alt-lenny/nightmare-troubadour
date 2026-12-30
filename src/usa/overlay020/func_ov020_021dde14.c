#include "../game/ov020_effect.h"

int func_ov020_021dde14(Ov020Effect *effect) {
    switch (effect->id) {
    case 0x1315:
    case 0x1449:
    case 0x144c:
    case 0x1452:
    case 0x1457:
        if (effect->category == 2) {
            return 0;
        }
        break;
    }
    return 1;
}
