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

extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);
extern int Ov020_AiRateLifeGain(int player);

int Ov020_AiRepliesWithGiftOfTheMysticalElf(Ov020Effect *effect) {
    int n = Ov020_CountMonstersWithFilters(1 - effect->player, 0, 0);

    n = n + Ov020_CountMonstersWithFilters(effect->player, 0, 0);
    if (n <= 2) {
        return 0;
    }
    return Ov020_AiRateLifeGain(effect->player);
}
