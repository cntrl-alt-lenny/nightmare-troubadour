#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);

int Ov020_FitsSlotSummonTrapStatThreshold(Ov020Effect *effect, int player, int slot) {
    if (player == effect->player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    if ((u16)(effect->event + 0xfffa) <= 1) {
        if (player != effect->departure.controller) {
            return 0;
        }
        if (slot != effect->departure.slot) {
            return 0;
        }
        switch (effect->id) {
        case 0x12e4:
            return Ov020_GetSlotAttack(player, slot) >= 1000;
        case 0x124f:
            return Ov020_GetSlotDefense(player, slot) <= 500;
        case 0x1250:
            return Ov020_GetSlotAttack(player, slot) <= 500;
        }
    }
    return 0;
}
