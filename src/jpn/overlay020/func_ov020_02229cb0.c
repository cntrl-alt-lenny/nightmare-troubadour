#include "../game/ov020_card_word.h"
#include "../game/ov020_turn_view.h"

void func_ov020_02229cb0(int player, int area, int index, int action) {
    Ov020CardWord *playerEntry;
    Ov020CardWord *indexEntry;

    data_ov020_0227f9cc.selectedPlayer = player;
    data_ov020_0227f9cc.selectedArea = area;
    data_ov020_0227f9cc.selectedIndex = index;
    data_ov020_0227f9cc.selectedAction = action;
    data_ov020_0227f9cc.selectionDone = 1;
    data_ov020_0227f9cc.actionState = 0;

    /* The original looks up each part of the card word separately. */
    data_ov020_0227f9cc.selectedId = Ov020_GetCardWord(player, area, index)->id;

    playerEntry = Ov020_GetCardWord(player, area, index);
    indexEntry = Ov020_GetCardWord(player, area, index);
    data_ov020_0227f9cc.selectedCopy = playerEntry->player + (indexEntry->index << 1);
    data_ov020_0227f9cc.selectionKind = 0;
}
