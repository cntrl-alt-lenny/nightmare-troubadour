#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021e2a24(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot);
extern int Card_IsUnion(int id);
extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

int Ov020_FitsSlotFormationUnion(Ov020Effect *effect, int player, int slot) {
    switch (effect->targets[2]) {
    case 1:
        if (func_ov020_021e2a24(effect, player, slot) != 0) {
            Ov020Effect card = {0};
            int i;

            card.player = player;
            card.slot = slot;
            card.category = 3;
            card.id = Ov020_GetSlot(player, slot)->card.id;
            card.copy = Ov020_GetSlot(player, slot)->card.player + (Ov020_GetSlot(player, slot)->card.index << 1);
            for (i = 0; i <= 4; i++) {
                if (i != slot && Ov020_FitsSlotEquipTarget(&card, player, i) != 0) {
                    return 1;
                }
            }
        }
        break;
    case 2: {
        int i;
        int side;

        if (effect->player != player) {
            return 0;
        }
        if (slot < 5 || slot >= 10) {
            return 0;
        }
        if (Ov020_GetSlot(player, slot)->card.id == 0) {
            return 0;
        }
        if (Card_IsUnion(Ov020_GetSlot(player, slot)->card.id) == 0) {
            return 0;
        }
        if (func_ov020_021be1c0(player, slot) == 0) {
            return 0;
        }
        for (side = 0; side < 2; side++) {
            for (i = 0; i <= 4; i++) {
                switch (Ov020_GetSlotLinkKind(side, i, player, slot)) {
                case 10:
                case 11:
                    return 1;
                }
            }
        }
        break;
    }
    case 3: {
        int target = Ov020_GetTargetSlot(effect, 0);
        int targetPlayer = (u8)target;
        int targetSlot = (u8)((u16)target >> 8);

        if (player == targetPlayer && slot != targetSlot) {
            if (Ov020_GetSlot(player, slot)->card.id != 0) {
                Ov020Effect card = {0};

                card.player = targetPlayer;
                card.slot = targetSlot;
                card.category = 3;
                card.id = Ov020_GetSlot(targetPlayer, targetSlot)->card.id;
                card.copy = Ov020_GetSlot(targetPlayer, targetSlot)->card.player + (Ov020_GetSlot(targetPlayer, targetSlot)->card.index << 1);
                return Ov020_FitsSlotEquipTarget(&card, player, slot);
            }
        }
        break;
    }
    }
    return 0;
}
