typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

extern int func_ov020_021dc4f0(int player, int count, int reason);

int Ov020_ResolveHirosShadowScout(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    func_ov020_021dc4f0(1 - effect->player, 3, effect->id);
    return 0;
}
