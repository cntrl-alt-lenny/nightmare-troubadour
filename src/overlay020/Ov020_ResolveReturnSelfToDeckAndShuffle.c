typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveReturnSelfToDeckAndShuffle(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    Ov020_ReturnSlotToDeck(effect, effect->player, effect->slot);
    Ov020_QueueDeckShuffle(effect->player);
    return 0;
}
