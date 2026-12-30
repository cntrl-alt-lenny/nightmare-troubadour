#include "../game/ov020_list_entries.h"

int func_ov020_02243ff4(int effectId, int index) {
    if (effectId == 0x1366 || effectId == 0x137d || effectId == 0x15e6) {
        int id = gOv020_CardListCards[index].id;
        if (id == 0x13c3 || id == 0x1596) {
            return 1;
        }
    }
    return 0;
}
