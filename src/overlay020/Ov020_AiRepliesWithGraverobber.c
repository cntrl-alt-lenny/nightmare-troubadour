#include "game/ov020_shared.h"

typedef struct {
    u16 cardId;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Ov020EffectView;

extern Ov020_0227f858 data_ov020_0227f858;

int Ov020_AiRepliesWithGraverobber(Ov020EffectView *effect, Ov020EffectView *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (previous->cardId) {
    case 0x1152:
        data_ov020_0227f858.unk10 = previous->unk8;
        return 1;
    }
    return 0;
}
