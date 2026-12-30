#include "../game/ov020_shared.h"
#include "../game/ov020_status.h"

extern void func_ov020_022686b4(Ov020_022834ac *menu, int button, int action);
extern void Ov020_SetCardTextView(int view);

void func_ov020_022681bc(Ov020_022834ac *menu, int index) {
    int i;
    int delay;

    if (menu->unk40[index] < 0) {
        return;
    }
    if (menu->unk40[index] != menu->actions[index]) {
        func_ov020_022686b4(menu, index, menu->unk40[index]);
        menu->unk54[index] = 4;
    }
    menu->current = index;
    if (index != 0) {
        if (data_ov020_02280448.unkA4 != 0) {
            Ov020_SetCardTextView(0);
        }
        for (i = 0; i < 5; i++) {
            if (i != index) {
                menu->unk40[i] = -1;
            }
        }
    }
    data_ov020_02280448.unkA8 = 0;
    menu->timer = 7;
    delay = data_ov020_02280448.unkAC;
    if (delay < 8) {
        delay = 8;
    }
    data_ov020_02280448.unkAC = delay;
    if (menu->actions[index] == 0xd) {
        data_ov020_02280edc.visible = 0;
    }
}
