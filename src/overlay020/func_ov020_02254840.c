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

extern int Ov020_CountSlotMatches(int player, int cardId);
extern int Ov020_AiCompareBoards(int player);

int func_ov020_02254840(Ov020Effect *effect) {
    int count;

    count = Ov020_CountSlotMatches(effect->player, 0x187c) +
            (Ov020_CountSlotMatches(effect->player, 0x1102) +
             Ov020_CountSlotMatches(effect->player, 0x1400));
    count -= (effect->slot <= 10);
    if (count > 0) {
        return 0;
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
