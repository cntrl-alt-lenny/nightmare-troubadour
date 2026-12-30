#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);
extern int func_ov020_021c4a50(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);
extern u16 func_ov020_021ba4e0(int player, int slot, int requireActive);

int func_ov020_021e4f38(Ov020Effect *effect, int player, int slot) {
    int type;

    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    type = func_ov020_021c4a50(player, slot);
    switch (effect->id) {
    case 0x119a:
        return type == 1;
    case 0x14d3:
        return type == 15 || type == 18;
    case 0x14e0:
        return Ov020_GetSlotDefense(player, slot) <= 800;
    case 0x15e4:
        if (((Ov020_GetSlot(player, slot)->flags >> 21) & 1) +
                ((Ov020_GetSlot(player, slot)->flags >> 22) & 1)) {
            if (func_ov020_021ba4e0(player, slot, 0) != 0xffff) {
                return 1;
            }
        }
        return 0;
    case 0x16ce:
        return type == 11 || type == 12;
    }
    return 0;
}
