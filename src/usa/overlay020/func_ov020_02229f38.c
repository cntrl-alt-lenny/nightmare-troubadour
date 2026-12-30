#include "../game/ov020_card_word.h"
#include "../game/ov020_turn_view.h"

void func_ov020_02229f38(int player, int area, int index, int action) {
    Ov020CardWord *playerEntry;
    Ov020CardWord *indexEntry;

    data_ov020_0227fc6c.selectedPlayer = player;
    data_ov020_0227fc6c.selectedArea = area;
    data_ov020_0227fc6c.selectedIndex = index;
    data_ov020_0227fc6c.selectedAction = action;
    data_ov020_0227fc6c.selectionDone = 1;
    data_ov020_0227fc6c.actionState = 0;

    /* The original looks up each part of the card word separately. */
    data_ov020_0227fc6c.selectedId = Ov020_GetCardWord(player, area, index)->id;

    playerEntry = Ov020_GetCardWord(player, area, index);
    indexEntry = Ov020_GetCardWord(player, area, index);
    data_ov020_0227fc6c.selectedCopy = playerEntry->player + (indexEntry->index << 1);
    data_ov020_0227fc6c.selectionKind = 0;
}
