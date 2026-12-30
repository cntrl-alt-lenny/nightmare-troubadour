#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);

int Ov020_AiRepliesWithEmergencyProvisions(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player && previous->slot >= 5 && previous->slot < 10) {
        if (previous->copy == Ov020_GetSlot(previous->player, previous->slot)->card.player +
                    Ov020_GetSlot(previous->player, previous->slot)->card.index * 2 &&
                !Card_IsMonster(previous->id) &&
                Card_GetIcon(previous->id) != 3 && Card_GetIcon(previous->id) != 4) {
            switch (previous->id) {
            case 0x1102:
            case 0x1231:
            case 0x1238:
            case 0x1400:
            case 0x1514:
            case 0x159c:
                return 0;
            default:
                return 1;
            }
        }
    }
    return 0;
}
