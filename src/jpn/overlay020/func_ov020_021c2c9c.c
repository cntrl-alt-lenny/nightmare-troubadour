#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_saved_slots.h"

extern void func_ov020_021bb2f0(Ov020CardWord *card);
extern void func_ov020_021c2df4(Ov020Slot *slot);
extern void Ov020_RemoveLinksFromSlot(int player, int slot);

void func_ov020_021c2c9c(int player, int area, int index) {
    Ov020CardWord *word = Ov020_GetCardWord(player, area, index);
    int slot;

    switch (area) {
    case 12:
        Ov020_RemoveExtraDeckCardByWord(player, word);
        return;
    case 13:
        Ov020_RemoveDeckCardByWord(player, word);
        return;
    case 14:
        Ov020_RemoveLastGraveCardByWord(player, word);
        func_ov020_021bb2f0(word);
        return;
    case 15:
        Ov020_RemoveRemovedCardByWord(player, word);
        return;
    case 11:
        Ov020_RemoveFromHand(player, word);
        return;
    }
    slot = area + index;
    if (slot > 10) {
        func_ov020_021c2df4(player == gOv020_Battle.player && area == gOv020_Battle.slot
                ? &gOv020_SavedBattleSlots[0] : &gOv020_SavedTargetSlot);
    } else {
        Ov020_RemoveLinksFromSlot(player, slot);
        func_ov020_021c2df4(Ov020_GetSlot(player, slot));
        gOv020_Duel.leavingSlots &= ~(1 << (index + (area + (player << 4))));
    }
}
