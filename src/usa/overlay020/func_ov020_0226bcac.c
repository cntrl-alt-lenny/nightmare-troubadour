#include "../game/ov020_status.h"

int func_ov020_0226bcac(Ov020DuelStatus *status) {
    int frame = status->resultBanner;

    if (frame != 0 && frame < 0x60) {
        return 1;
    }
    if (status->changeTimer > 0 || status->playerScale > 0) {
        return 1;
    }
    return 0;
}
