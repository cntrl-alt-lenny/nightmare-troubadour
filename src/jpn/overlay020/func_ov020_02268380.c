#include "../game/ov020_view.h"
#include "../game/ov020_shared.h"

extern void func_ov020_022653bc(Ov020BoardMarkers *arg0);

void func_ov020_02268380(Ov020_022834ac *menu, int active) {
    int i = 0;

    menu->active = active;
    menu->timer = 0;
    menu->selection.location.area = 0x1f;
    if (menu->active != 0) {
        for (; i < 5; i++) {
            menu->unk40[i] = -1;
            menu->actions[i] = menu->unk40[i];
            menu->unk54[i] = 0;
        }
        menu->unk40[0] = data_ov020_02280448.unkA4 + 0xd;
        func_ov020_022653bc(&data_ov020_02280840.markers);
    } else {
        for (i = 0; i < 5; i++) {
            menu->unk40[i] = -1;
        }
    }
}
