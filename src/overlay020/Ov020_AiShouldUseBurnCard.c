typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountInDeck(int player, int cardId);

int Ov020_AiShouldUseBurnCard(Ov020Effect *effect) {
    int copiesInHand;

    if (func_ov020_021c45c8(effect->player, 0x159b) != 0) {
        return 1;
    }
    copiesInHand = Ov020_CountInHand(effect->player, 0x159b);
    return copiesInHand + Ov020_CountInDeck(effect->player, 0x159b) == 0;
}
