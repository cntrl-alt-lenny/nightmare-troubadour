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

int Ov020_AiAcceptsFieldDuplicate(Ov020Effect *effect, Ov020Effect *previous) {
    return Ov020_CountSlotMatches(effect->player, effect->id) - (effect->slot <= 10) <= 0;
}
