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

extern int func_ov020_0224d9cc(int player);
extern int Ov020_AiCompareBoards(int player);

int func_ov020_02254328(Ov020Effect *effect) {
    if (func_ov020_0224d9cc(effect->player) != 0) {
        return 1;
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
