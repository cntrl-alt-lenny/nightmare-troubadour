#include "../game/ov020_turn_view.h"

int func_ov020_022688e4(unsigned short *active) {
    if (*active != 0) {
        if (data_ov020_0227fc6c.selectionKind == 1) {
            return 1;
        }
    }
    return 0;
}
