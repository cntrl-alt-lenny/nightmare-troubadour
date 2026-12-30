#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020EffectView;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_CanActivateColdWave(Ov020EffectView *effect) {
    if (data_ov020_0228204c.phase != 2) {
        return 0;
    }
    return ((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 19) & 1) == 0;
}
