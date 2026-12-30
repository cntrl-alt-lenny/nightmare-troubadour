#include "../game/ov020_list.h"

int func_ov020_021b7dfc(void) {
    int limit = 1;
    int mode = gOv020_CardList.mode;

    if (mode <= 5) {
        return 0;
    }
    if (mode > 6 && mode <= 0x26) {
        limit = mode - 6;
    } else if (mode > 0x27 && mode <= 0x47) {
        limit = mode - 0x27;
    }
    if (limit >= gOv020_CardList.count) {
        limit = gOv020_CardList.count;
    }
    return limit;
}
