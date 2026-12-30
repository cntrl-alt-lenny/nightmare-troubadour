#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 1;
    u16 unk4_1 : 1;
    u16 unk4_2 : 1;
    u16 unk4_3 : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[3];
} Ov020EffectView;

extern void Ov020_BeginEventGroup(void);
extern int func_ov020_021bfe00(int player, int slot, int cardId);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int func_ov020_021bc568(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveCollectedPower(Ov020EffectView *effect, Ov020EffectView *previous) {
    int target, targetPlayer, targetSlot, i, player, slot;
    u16 id;

    if (effect->unk4_2) {
        return 0;
    }
    if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0)) {
        target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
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
                player = data_ov020_0228204c.turnPlayer ^ i;
                for (slot = 5; slot < 10; slot++) {
                    id = Ov020_GetSlot(player, slot)->card.id;
                    if (id != 0 && func_ov020_021bfe00(player, slot, id) &&
                            !Ov020_GetSlotLinkKind(targetPlayer, targetSlot, player, slot)) {
                        if (func_ov020_021bc568(player, slot, targetPlayer, targetSlot)) {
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
            Ov020_DestroySlots((Ov020Effect *)effect, effect->targets[1] | (effect->targets[2] << 16));
            Ov020_EndEventGroup();
            return 0;
        }
    }
    return 0;
}
