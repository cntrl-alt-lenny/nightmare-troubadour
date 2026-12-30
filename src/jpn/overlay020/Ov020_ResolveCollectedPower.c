#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_BeginEventGroup(void);
extern int func_ov020_021bdc08(int player, int slot, int cardId);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int func_ov020_021ba370(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveCollectedPower(Ov020Effect *effect, Ov020Effect *previous) {
    int target, targetPlayer, targetSlot, i, player, slot;
    u16 id;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0)) {
        target = Ov020_GetTargetSlot(effect, 0);
        targetPlayer = target & 0xff;
        targetSlot = ((int)(u16)target >> 8) & 0xff;
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            effect->targets[1] = 0;
            effect->targets[2] = 0;
            Ov020_BeginEventGroup();
            return 0x7f;
        case 0x7f:
            for (i = 0; i < 2; i++) {
                player = data_ov020_0227f9cc.turnPlayer ^ i;
                for (slot = 5; slot < 10; slot++) {
                    id = Ov020_GetSlot(player, slot)->card.id;
                    if (id != 0 && func_ov020_021bdc08(player, slot, id) &&
                            !Ov020_GetSlotLinkKind(targetPlayer, targetSlot, player, slot)) {
                        if (func_ov020_021ba370(player, slot, targetPlayer, targetSlot)) {
                            if ((Ov020_GetSlot(player, slot)->flags >> 1) & 1) {
                                if (player == previous->player && slot == previous->slot) {
                                    previous->targets[0] = effect->targets[0];
                                }
                            } else {
                                Ov020_ChangeEquipTarget((u8)player | ((u8)slot << 8), target);
                                return 0x7f;
                            }
                        } else {
                            effect->targets[player + 1] |= 1 << slot;
                        }
                    }
                }
            }
            return 0x7e;
        case 0x7e:
            Ov020_DestroySlots(effect, effect->targets[1] | (effect->targets[2] << 16));
            Ov020_EndEventGroup();
            return 0;
        }
    }
    return 0;
}
