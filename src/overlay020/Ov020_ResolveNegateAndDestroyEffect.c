typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

extern void func_ov020_021d43d0(int player, int area, int copy);
extern int func_ov020_021d79cc(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    func_ov020_021d43d0(previous->player, previous->slot, previous->copy);
    func_ov020_021d79cc(effect, previous->player, previous->slot);
    return 0;
}
