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

extern void Ov020_QueueShowCardEffect(int player, int cardId);

int func_ov020_022193d0(Ov020Effect *effect) {
    Ov020_QueueShowCardEffect(effect->player, effect->id);
    return 1;
}
