#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern int Ov020_HasResolveEffectHandler(Ov020Effect *effect);
extern u32 Card_GetIcon(int id);

int func_ov020_021eec30(Ov020Effect *effect) {
    if (effect->activationNegated) {
        return 0;
    }
    if (!Ov020_HasResolveEffectHandler(effect)) {
        return 0;
    }
    if (effect->effectNegated) {
        switch (Card_GetIcon(effect->id)) {
        case 2:
        case 3:
            break;
        default:
            switch (effect->id) {
            case 0xfee:
            case 0x1103:
            case 0x1231:
            case 0x1238:
            case 0x1243:
            case 0x12d2:
            case 0x12de:
            case 0x13eb:
            case 0x13f0:
            case 0x1432:
            case 0x14b2:
            case 0x1514:
            case 0x166c:
            case 0x16a2:
            case 0x1710:
            case 0x17f6:
                if (effect->category != 0) {
                    return 0;
                }
                break;
            default:
                return 0;
            }
        }
    }
    switch (Card_GetIcon(effect->id)) {
    case 2:
    case 3:
    case 4:
        switch (effect->id) {
        case 0x1232:
        case 0x146f:
        case 0x150d:
        case 0x15ee:
            break;
        default:
            if (effect->category != 2) {
                if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                        Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
                    return 0;
                }
            }
            break;
        }
    }
    return 1;
}
