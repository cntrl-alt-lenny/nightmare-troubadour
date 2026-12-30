#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void Ov020_QueueEquipLink(int player, u16 equip, u16 target);

int Ov020_ResolveKunaiWithChain(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80: {
        int target;

        gOv020_Chain.resolveValue = 0;
        Ov020_BeginEventGroup();
        if (effect->targets[2] != 2) {
            if (Ov020_IsTargetStillThere(effect, gOv020_Chain.resolveValue, &target)) {
                int player = target & 0xff;
                int slot = ((int)(u16)target >> 8) & 0xff;

                if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                        Ov020_GetSlot(player, slot)->battlePosition == 0 && effect->player != player) {
                    Ov020_TryChangePosition(effect, player, slot, 0, 0);
                }
            }
            gOv020_Chain.resolveValue++;
        }
        return 0x7f;
    }
    case 0x7f: {
        int target;

        if (effect->targets[2] != 1 &&
                Ov020_IsTargetStillThere(effect, gOv020_Chain.resolveValue, &target)) {
            int player = target & 0xff;
            int slot = ((int)(u16)target >> 8) & 0xff;

            if (effect->id == Ov020_GetSlot(effect->player, effect->slot)->card.id &&
                    Ov020_GetSlot(player, slot)->card.id != 0 &&
                    Ov020_GetSlot(player, slot)->faceUp != 0 && effect->player == player) {
                Ov020_QueueEquipLink(effect->player,
                        (u16)((u8)effect->player | ((u8)effect->slot << 8)), (u16)target);
                return 0x7e;
            }
        }
        effect->sendToGrave = 1;
        return 0x7e;
    }
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
