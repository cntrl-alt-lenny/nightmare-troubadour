typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);

int func_ov020_02206108(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    Ov020_SendDeckTopToGrave(1 - effect->player, 5, 1);
    return 0;
}
