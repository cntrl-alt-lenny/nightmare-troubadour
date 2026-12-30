#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202b314(int id);
extern int func_ov020_021c27a8(int player, int slot);

int func_ov020_0224c5f8(Ov020EffectView *effect) {
    int i;

    for (i = 0; i <= 4; i++) {
        if (func_0202b314(func_ov020_021ca8b8(effect->player, i)->unk0) != 0 &&
                func_ov020_021ca8b8(effect->player, i)->unkC != 0) {
            if (data_ov020_0228204c.turnPlayer != effect->player ||
                    func_ov020_021c27a8(effect->player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
