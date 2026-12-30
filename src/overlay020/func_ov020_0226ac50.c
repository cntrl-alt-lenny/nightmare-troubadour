#include "game/ov020_turn_view.h"

int func_ov020_0226ac50(unsigned short *active) {
    if (*active != 0) {
        if (data_ov020_0228204c.selectionKind == 1) {
            return 1;
        }
    }
    return 0;
}
