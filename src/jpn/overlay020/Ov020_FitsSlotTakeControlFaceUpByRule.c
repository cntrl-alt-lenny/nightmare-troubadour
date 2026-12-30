#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);
/* Empty parameter list: the definition names two parameters, but this caller passes a third (the effect id). */
extern int Ov020_CanChangeControl(int player, int slot, int unused);
extern int func_ov020_021c4a50(int player, int slot);

int Ov020_FitsSlotTakeControlFaceUpByRule(Ov020Effect *effect, int player, int slot) {
    int kind;

    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (Ov020_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    kind = func_ov020_021c4a50(player, slot);
    switch (effect->id) {
    case 0x13b0:
        return kind == 7;
    case 0x14cd:
        return kind == 3;
    case 0x14ce:
        return kind == 1;
    default:
        return 1;
    }
}
