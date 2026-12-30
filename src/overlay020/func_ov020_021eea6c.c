#include "game/ov020_chain_state.h"

int func_ov020_021eea6c(Ov020Effect *effect) {
    u32 i;
    u32 value;

    switch (effect->event) {
    case 6: case 7: case 8: case 11: case 12: case 22:
    case 25: case 26: case 27:
        value = effect->value & 0xff;
        break;
    case 28: case 29: case 30:
        break;
    default:
        return 0;
    }
    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        switch (effect->event) {
        case 6: case 7: case 8: case 11: case 12: case 22:
        case 25: case 26: case 27:
            if (effect->event == gOv020_Chain.events[i] &&
                value == (gOv020_Chain.details[i] & 0xff)) {
                return 0;
            }
            break;
        case 28: case 29: case 30:
            switch (gOv020_Chain.events[i]) {
            case 28: case 29: case 30:
                return 0;
            }
            break;
        }
    }
    return 1;
}
