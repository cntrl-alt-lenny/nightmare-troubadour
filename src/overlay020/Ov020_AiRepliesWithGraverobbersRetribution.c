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

extern int func_ov020_021c536c(int player);

int Ov020_AiRepliesWithGraverobbersRetribution(Ov020Effect *effect) {
    return func_ov020_021c536c(1 - effect->player);
}
