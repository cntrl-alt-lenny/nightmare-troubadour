#include "../game/ov020_turn_view.h"

extern int func_ov020_021d3820(int player, int slot, int toggleFace, int minFlipKind, int e);

void Ov020_ChangeSelectedBattlePosition(int action) {
    switch (action) {
    case 8:
    case 9:
        func_ov020_021d3820(data_ov020_0227f9cc.selectedPlayer,
                data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex, 0, 0, 1);
        break;
    }
    data_ov020_0227f9cc.selectionDone = 0;
}
