#include "../game/ov020_turn_view.h"

extern int func_ov020_021d39e8(int player, int slot, int toggleFace, int minFlipKind, int e);

void Ov020_ChangeSelectedBattlePosition(int action) {
    switch (action) {
    case 8:
    case 9:
        func_ov020_021d39e8(data_ov020_0227fc6c.selectedPlayer,
                data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex, 0, 0, 1);
        break;
    }
    data_ov020_0227fc6c.selectionDone = 0;
}
