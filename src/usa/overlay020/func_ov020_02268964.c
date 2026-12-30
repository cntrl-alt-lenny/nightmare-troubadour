#include "../game/ov020_shared.h"

extern void func_ov020_02268a00(void *unused, int slot, int action);

int func_ov020_02268964(Ov020_022834ac *menu, int action) {
    int i, oldest;

    for (i = oldest = 0; i < 5; i++) {
        if (menu->keys[i] == action) {
            menu->ages[i] = 0;
            return (i << 12) + 0x1800;
        }
    }
    for (i = 1; i < 5; i++) {
        if (menu->ages[i] > menu->ages[oldest]) {
            oldest = i;
        }
    }
    func_ov020_02268a00(menu, oldest, action);
    menu->keys[oldest] = action;
    menu->ages[oldest] = 0;
    return (oldest << 12) + 0x1800;
}
