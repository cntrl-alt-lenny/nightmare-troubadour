#include "game/ov020_turn_view.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);

void func_ov020_0222c098(int player, int area, int index, int action) {
    Ov020CardWord *playerEntry;
    Ov020CardWord *indexEntry;

    data_ov020_0228204c.selectedPlayer = player;
    data_ov020_0228204c.selectedArea = area;
    data_ov020_0228204c.selectedIndex = index;
    data_ov020_0228204c.selectedAction = action;
    data_ov020_0228204c.selectionDone = 1;
    data_ov020_0228204c.actionState = 0;

    /* The original looks up each part of the card word separately. */
    data_ov020_0228204c.selectedId = Ov020_GetCardWord(player, area, index)->id;

    playerEntry = Ov020_GetCardWord(player, area, index);
    indexEntry = Ov020_GetCardWord(player, area, index);
    data_ov020_0228204c.selectedCopy = playerEntry->player + (indexEntry->index << 1);
    data_ov020_0228204c.selectionKind = 0;
}
