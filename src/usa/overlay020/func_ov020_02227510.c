#include "../game/ov020_slot_stats.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021d5418(Ov020Effect *effect, int player, int slot, int toPlayer, int toSlot);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02227510(void) {
    int pass;
    int player;
    int slot;
    int id;
    int reservation;
    int backSlot;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227fc6c.turnPlayer ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            id = Ov020_GetSlot(player, slot)->card.id;
            if (Ov020_IsTrapMonster(player, slot)) {
                reservation = Ov020_GetSlotEffectValue(player, slot, 0x1472);
                if ((u8)reservation == player) {
                    Ov020Effect effect = {0};

                    backSlot = (u8)((u16)reservation >> 8);
                    effect.id = id;
                    effect.copy = (u16)(Ov020_GetSlot(player, slot)->card.player
                            + (Ov020_GetSlot(player, slot)->card.index << 1));
                    effect.player = (u16)player;
                    effect.slot = (u16)slot;
                    effect.category = 1;
                    if (backSlot < 0 || Ov020_GetSlot(player, backSlot)->card.id != 0) {
                        Ov020_DestroySlot(&effect, player, slot);
                        return 1;
                    }
                    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
                        func_ov020_021d5418(&effect, player, slot, player, backSlot);
                        Ov020_QueueSetSlotFlag(player, backSlot, 0x13, 1);
                        return 1;
                    }
                    if ((Ov020_GetSlot(player, slot)->flags >> 5) & 1) {
                        func_ov020_021d5418(&effect, player, slot, player, backSlot);
                        return 1;
                    }
                } else {
                    Ov020_QueueRemoveSlotEffect(player, slot, 0x1472, 1);
                    Ov020_QueueAddSlotEffect(player, slot, 0x1472, 5,
                            (u16)((u8)player | ((u8)(Ov020_FindFreeSpellZone(player) < 0
                                    ? 0 : Ov020_FindFreeSpellZone(player)) << 8)));
                }
            }
        }
    }
    return 0;
}
