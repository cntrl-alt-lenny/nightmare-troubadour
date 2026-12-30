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

extern int func_ov020_022544b4(Ov020Effect *effect, Ov020Effect *context);

int func_ov020_02254480(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->category != 0) {
        return 1;
    }
    return func_ov020_022544b4(effect, context);
}
