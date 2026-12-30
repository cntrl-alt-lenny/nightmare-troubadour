typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern int func_ov020_021c45c8(int player, int cardId);

int func_ov020_02252f28(Ov020Effect *effect) {
    return func_ov020_021c45c8(effect->player, 0xff8) > 0;
}
