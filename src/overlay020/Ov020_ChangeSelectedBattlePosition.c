#include "game/ov020_turn_view.h"

extern int func_ov020_021d5aa4(int player, int slot, int toggleFace, int minFlipKind, int e);

void Ov020_ChangeSelectedBattlePosition(int action) {
    switch (action) {
    case 8:
    case 9:
        func_ov020_021d5aa4(data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex, 0, 0, 1);
        break;
    }
    data_ov020_0228204c.selectionDone = 0;
}
