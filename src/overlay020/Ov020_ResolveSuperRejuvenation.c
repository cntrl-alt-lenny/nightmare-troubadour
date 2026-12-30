#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

extern Ov020_02280274 data_ov020_02280274;
extern int func_ov020_021bc350(int player, int slot, int effectId, int wantedKind);
extern int Ov020_QueueEffectDraw(int player, int count);

int Ov020_ResolveSuperRejuvenation(Ov020EffectView *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        data_ov020_02280274.targetIndex = func_ov020_021bc350(effect->player, 11, effect->id, 2);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02280274.targetIndex == 0) {
            return 0;
        }
        Ov020_QueueEffectDraw(effect->player, 1);
        data_ov020_02280274.targetIndex--;
        return 0x7f;
    }
    return 0;
}
