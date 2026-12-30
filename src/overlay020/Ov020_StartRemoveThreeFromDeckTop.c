typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 3;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

extern void func_ov020_021dc4ac(int player, int count);

int Ov020_StartRemoveThreeFromDeckTop(Ov020Effect *effect) {
    func_ov020_021dc4ac(effect->player, 3);
    return 1;
}
