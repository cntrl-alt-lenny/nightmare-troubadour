typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221aab0(Ov020Effect *effect, int player, int slot) {
    if (Ov020_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->choiceCount) {
    case 0:
        return player != effect->player;
    case 1:
        return player == effect->player;
    }
    return 1;
}
