#include "../game/ov020_turn_view.h"

int func_ov020_02268650(unsigned short *active) {
    if (*active != 0) {
        if (data_ov020_0227f9cc.selectionKind == 1) {
            return 1;
        }
    }
    return 0;
}
