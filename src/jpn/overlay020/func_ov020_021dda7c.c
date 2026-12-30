#include "../game/ov020_effect.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);

int func_ov020_021dda7c(Ov020Effect *effect) {
    if (effect->category == 2) {
        return 0;
    }
    if (effect->sendToGrave != 0) {
        return 1;
    }
    if (Card_IsMonster(effect->id) != 0) {
        return 0;
    }
    switch (Card_GetIcon(effect->id)) {
    case 2:
    case 3:
    case 4:
        return 0;
    }
    switch (effect->id) {
    case 0xfee:
        return 0;
    case 0x1102:
    case 0x1231:
    case 0x1238:
    case 0x1400:
    case 0x1514:
    case 0x159c:
        return effect->effectNegated;
    default:
        return 1;
    }
}
