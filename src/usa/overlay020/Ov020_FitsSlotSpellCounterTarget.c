#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Card_GetSpellCounterLimit(int id);

int Ov020_FitsSlotSpellCounterTarget(Ov020Effect *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (effect->copy == Ov020_GetSlot(player, slot)->card.player +
            Ov020_GetSlot(player, slot)->card.index * 2) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    return Ov020_GetSlotSpellCounterCount(player, slot) < Card_GetSpellCounterLimit(id);
}
