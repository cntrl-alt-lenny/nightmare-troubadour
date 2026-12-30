#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);

int Ov020_CanActivateMagiciansUnite(Ov020EffectView *effect) {
    int i;
    int count = 0;

    if (data_ov020_0228204c.phase != 2) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (func_ov020_021ca8b8(effect->player, i)->id != 0 && func_ov020_021ca8b8(effect->player, i)->unkC != 0 &&
                func_ov020_021ca8b8(effect->player, i)->unk8 == 0 && func_ov020_021c6c50(effect->player, i) == 0x12) {
            count++;
        }
    }
    return count >= 2;
}
