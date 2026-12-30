#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0x414];
    u32 unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021d4b3c(Ov020_021d4b3c *effect, int player, Ov020CardWord *card);

int func_ov020_021fafac(Ov020_021d4b3c *effect) {
    if (effect->targetCount != 0) {
        int index = func_ov020_021bdd4c(effect->player, effect->targets[effect->targetCount - 1]);

        if (index >= 0) {
            func_ov020_021d4b3c(effect, effect->player, (Ov020CardWord *)(&data_ov020_0228104c[effect->player & 1].unk414[index]));
        }
        effect->targetCount--;
        return 0x80;
    }
    return 0;
}
