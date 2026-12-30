typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
} Ov020Effect;

extern void func_ov020_021d595c(int player, int slot, u16 id, int opposing);

int Ov020_ResolveSetSelfFaceDownDefence(Ov020Effect *effect) {
    func_ov020_021d595c(effect->player, effect->slot, effect->id, 0);
    return 0;
}
