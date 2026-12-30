#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern int func_ov020_021c4a50(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveDestroyJarAndTurnDragons(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int side;
    int slot;
    int mask;
    int i;
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        mask = 0;
        for (side = 0; side < 2; side++) {
            for (slot = 5; slot < 10; slot++) {
                if (Ov020_GetSlot(side, slot)->card.id == 0x10ef &&
                        Ov020_GetSlot(side, slot)->faceUp != 0) {
                    mask |= 1 << (slot + side * 16);
                }
            }
        }
        Ov020_DestroySlots(effect, mask);
        return mask != 0 ? 0x7f : 1;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0227f9cc.turnPlayer ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                        Ov020_GetSlot(player, slot)->faceUp != 0 &&
                        Ov020_GetSlot(player, slot)->battlePosition != 0 &&
                        func_ov020_021c4a50(player, slot) == 1) {
                    Ov020_TryChangePosition(effect, player, slot, 0, 0);
                }
            }
        }
        return 1;
    }
    return 0;
}
