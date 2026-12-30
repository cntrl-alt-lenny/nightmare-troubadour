typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

extern int func_ov020_021bdd4c(int player, int copy);
extern void func_ov020_021d53cc(int player, int copy, int flag);

int Ov020_ResolveReturnGraveChoiceToDeck(Ov020Effect *effect) {
    int copy;

    if (effect->choiceCount == 1) {
        copy = effect->targets[0];
        if (func_ov020_021bdd4c(effect->player, copy) >= 0) {
            if (effect->id == 0x16d5) {
                func_ov020_021d53cc(effect->player, copy, 0);
            } else {
                func_ov020_021d53cc(effect->player, copy, 1);
            }
        }
    }
    return 0;
}
