#include "game/ov020_shared.h"

extern int func_020292d0(int id);

int func_ov020_021bec00(Ov020_021bec00 *effect) {
    switch (func_020292d0(effect->id)) {
    case 1:
        return 1;
    case 2:
        switch (effect->id) {
        case 0x133b:
        case 0x1449:
        case 0x144c:
        case 0x1452:
        case 0x1457:
        case 0x1549:
        case 0x179a:
            return effect->category == 2;
        case 0x1534:
        case 0x187f:
            return effect->category == 1;
        case 0x1686:
            return effect->unk8[2] == 2;
        }
        break;
    }
    return 0;
}
