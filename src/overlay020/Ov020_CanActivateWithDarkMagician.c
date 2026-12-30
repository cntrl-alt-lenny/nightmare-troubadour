typedef unsigned short u16;

typedef struct {
    u16 card;
    u16 player : 1;
} Ov020Effect;

extern int func_ov020_021c45c8(int player, int cardId);

int Ov020_CanActivateWithDarkMagician(Ov020Effect *effect) {
    if (func_ov020_021c45c8(effect->player, 0xfc9) > 0) {
        return 1;
    }
    return func_ov020_021c45c8(effect->player, 0x142d) > 0;
}
