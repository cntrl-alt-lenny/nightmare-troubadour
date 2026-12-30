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

extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);

int func_ov020_02254fe0(Ov020Effect *effect) {
    return Ov020_CountFittingSlotsOf(effect, effect->player) > 1;
}
