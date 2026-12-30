#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CountMonsters(int player);
/* Empty parameter list: the definition has two parameters, but this caller also passes a 0 in r2. */
extern int Ov020_AiCountPriorityMonsterTargets(Ov020Effect *effect, int player, int unused);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_02251e4c(Ov020Effect *effect) {
    int i;
    int count = 0;

    /* The game compares the negated count, which is always zero or one, so it stops here. */
    if ((!Ov020_CountMonsters(effect->player)) < 3) {
        return 0;
    }
    if (Ov020_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (func_ov020_021ca8b8(1 - effect->player, i)->unk0 != 0 &&
            func_ov020_021ca8b8(1 - effect->player, i)->unk8 != 0) {
            count++;
        }
    }
    return count >= 3;
}
