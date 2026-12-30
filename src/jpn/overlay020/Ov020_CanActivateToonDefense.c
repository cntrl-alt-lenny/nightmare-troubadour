#include "../game/ov020_battle.h"

extern int Card_IsToon(int id);
extern int func_ov020_021c4a60(int player, int slot);
extern int func_ov020_021ba8e4(int player, int sourceId);

int Ov020_CanActivateToonDefense(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous != 0 && previous->id == effect->id) {
        return 0;
    }
    if (effect->event == 0x12) {
        int target = gOv020_Battle.other;
        int slot = gOv020_Battle.otherSlot;

        if (target == effect->player && gOv020_Battle.direct == 0) {
            if (Card_IsToon(Ov020_GetSlot(target, slot)->card.id) != 0 &&
                    Ov020_GetSlot(target, slot)->faceUp != 0 &&
                    func_ov020_021c4a60(target, slot) <= 4 &&
                    func_ov020_021ba8e4(target, 0x1318) == 0) {
                return 2;
            }
        }
    }
    return effect->category == 0 ? 1 : 0;
}
