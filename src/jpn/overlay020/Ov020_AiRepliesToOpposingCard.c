#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

int Ov020_AiRepliesToOpposingCard(Ov020Effect *effect, Ov020Effect *previous) {
    int target;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (previous->id) {
    case 0x12e6:
    case 0x12eb:
    case 0x132d:
    case 0x134c:
    case 0x134d:
    case 0x1364:
    case 0x137c:
    case 0x149b:
        target = Ov020_GetTargetSlot(previous, 0);
        switch (Ov020_GetSlot((u8)target, (u8)((u16)target >> 8))->card.id) {
        case 0x10dd:
        case 0x12fe:
            return 0;
        }
        break;
    case 0x10f8:
    case 0x10f9:
    case 0x10fa:
    case 0x10fb:
    case 0x10fc:
    case 0x12e8:
        return 0;
    case 0x10fd:
    case 0x10fe:
    case 0x10ff:
    case 0x1100:
    case 0x1101:
    case 0x12e9:
    case 0x1307:
        if (gOv020_Duel.players[effect->player & 1].lifePoints > 1000) {
            return 0;
        }
        break;
    }
    return 1;
}
