#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot);
extern int func_ov020_021ba4b4(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov020_FitsSlotCardAttachedToMonster(Ov020Effect *unusedEffect, int player, int slot);

int Ov020_FitsSlotCyberRaider(Ov020Effect *effect, int player, int slot) {
    int side;
    int monsterSlot;

    if (slot < 5 || slot >= 10) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    if (effect->targets[2] == 2) {
        for (side = 0; side < 2; side++) {
            for (monsterSlot = 0; monsterSlot <= 4; monsterSlot++) {
                if (Ov020_GetSlot(side, monsterSlot)->card.id != 0) {
                    if (Ov020_HasAttachmentFromSlot(player, slot, side, monsterSlot) != 0) {
                        if (effect->player != side || effect->slot != monsterSlot) {
                            if (func_ov020_021ba4b4(player, slot, effect->player, effect->slot) != 0) {
                                return 1;
                            }
                        }
                        return 0;
                    }
                }
            }
        }
    } else {
        return Ov020_FitsSlotCardAttachedToMonster(effect, player, slot);
    }
    return 0;
}
