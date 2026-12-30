#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern int Ov020_CountFaceUpCards(int cardId);
extern void func_ov020_021db984(int player, u16 a, int b);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int func_ov020_021bb8ac(int player, int slot);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

void func_ov020_02228c84(int standbyPlayer, int skip) {
    int player, slot, enabled;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x1009 &&
                    Ov020_GetSlot(player, slot)->faceUp != 0) {
                if (Ov020_CountFaceUpCards(0xff9) != 0) {
                    enabled = ((Ov020_GetSlot(player, slot)->flags >> 5) & 1) == 0;
                    if (enabled && ((Ov020_GetSlot(player, slot)->flags >> 4) & 1) == 0) {
                        func_ov020_021db984(player, Ov020_GetSlot(player, slot)->card.id, slot);
                        Ov020_QueueSetSlotFlag(player, slot, 4, 1);
                    }
                    if (player == standbyPlayer && func_ov020_021bb8ac(player, slot) < 4) {
                        Ov020_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        if (enabled && skip == 0) {
                            func_ov020_021db984(player, Ov020_GetSlot(player, slot)->card.id, slot);
                            Ov020_QueueAddSlotEffect(player, slot, 0x1009, 3, 0);
                        }
                    }
                } else {
                    Ov020_QueueSetSlotFlag(player, slot, 4, 0);
                    Ov020_QueueRemoveSlotEffect(player, slot, 0x1009, 1);
                    Ov020_QueueIncrementOrResetSlotCounter(player, slot, 0);
                }
            }
        }
    }
}
