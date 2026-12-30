typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

typedef struct {
    char pad0[0x484];
    Ov020Effect *effect;
} UnkState;

extern UnkState data_ov020_02280274;
extern int func_ov020_02218af0(int player, int area, int index);

int func_ov020_02218aa4(int player, int area, int index) {
    Ov020Effect *effect = data_ov020_02280274.effect;

    if (player == (effect->player ^ effect->swapPlayer)) {
        return func_ov020_02218af0(player, area, index);
    }
    return 0;
}
