#include "game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int data_ov020_02276770[];
extern int func_ov020_021c5778(int player, int card);
extern void func_ov020_021d45b4(int player, int area, int value);

int func_ov020_0221b5e4(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 3; i++) {
        int index = func_ov020_021c5778(effect->player, data_ov020_02276770[i]);

        if (index >= 0) {
            Ov020CardWord *cards = data_ov020_0228104c[effect->player & 1].unk414;
            int value = cards[index].index * 2 + cards[index].player;

            func_ov020_021d45b4(effect->player, 14, value);
            Ov020_AppendEffectChoice(effect, value);
        } else {
            return -1;
        }
    }
    return 1;
}
