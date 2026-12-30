typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_CountInDeck(int player, int cardId);

int func_ov020_021f99f4(Ov020Effect *effect) {
    return Ov020_CountInDeck(effect->player, 0x13ea) != 0;
}
