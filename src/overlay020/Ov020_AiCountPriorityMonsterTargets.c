#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_02244aa4(int player, int slot, int unk2);

int Ov020_AiCountPriorityMonsterTargets(Ov020Effect *effect, int player, int unused) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= 4; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unkC != 0 &&
            Ov020_EffectFitsSlot(effect, player, slot) != 0 &&
            func_ov020_02244aa4(player, slot, 0) != 0) {
            count++;
        }
    }
    return count;
}
