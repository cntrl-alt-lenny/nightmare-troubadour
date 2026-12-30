#include "../game/ov020_chain_state.h"

extern Ov020Effect data_ov020_0227e194[];

int func_ov020_021bdc80(int a, int b, u32 player, u32 slot) {
    int i;
    int j;
    Ov020Effect *effect;
    u16 key;

    i = gOv020_Chain.unk590 - 1;
    if (i >= 0) {
        effect = &data_ov020_0227e194[i];
        key = (u8)a | ((u8)b << 8);
        do {
            if (effect->player == player && effect->slot == slot) {
                for (j = 0; j < effect->targetCount; j++) {
                    if (key == Ov020_GetTargetSlot(effect, j)) {
                        return 1;
                    }
                }
            }
            effect--;
        } while (--i >= 0);
    }
    return 0;
}
