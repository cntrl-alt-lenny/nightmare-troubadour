#include "game/ov020_shared.h"
#include "game/ov020_status.h"

extern Ov020_02282ac8 data_ov020_02282ac8;
extern Ov020StatusPanel data_ov020_02283560;
extern void func_ov020_0226acb4(Ov020_0226a7bc *menu, int button, int action);
extern void Ov020_SetCardTextView(int view);

void func_ov020_0226a7bc(Ov020_0226a7bc *menu, int index) {
    int i;
    int delay;

    if (menu->unk40[index] < 0) {
        return;
    }
    if (menu->unk40[index] != menu->actions[index]) {
        func_ov020_0226acb4(menu, index, menu->unk40[index]);
        menu->unk54[index] = 4;
    }
    menu->unk68 = index;
    if (index != 0) {
        if (data_ov020_02282ac8.unkA4 != 0) {
            Ov020_SetCardTextView(0);
        }
        for (i = 0; i < 5; i++) {
            if (i != index) {
                menu->unk40[i] = -1;
            }
        }
    }
    data_ov020_02282ac8.unkA8 = 0;
    menu->unk70 = 7;
    delay = data_ov020_02282ac8.unkAC;
    if (delay < 8) {
        delay = 8;
    }
    data_ov020_02282ac8.unkAC = delay;
    if (menu->actions[index] == 0xd) {
        data_ov020_02283560.visible = 0;
    }
}
