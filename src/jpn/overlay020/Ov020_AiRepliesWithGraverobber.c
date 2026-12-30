#include "../game/ov020_shared.h"

int Ov020_AiRepliesWithGraverobber(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (previous->id) {
    case 0x1152:
        data_ov020_0227d1d8.unk10 = previous->targets[0];
        return 1;
    }
    return 0;
}
