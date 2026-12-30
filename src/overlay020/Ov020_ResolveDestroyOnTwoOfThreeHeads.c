typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6E;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern void func_ov020_02238c34(int player, int slot, int count, int prediction);
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);

int Ov020_ResolveDestroyOnTwoOfThreeHeads(Ov020Effect *effect) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location)) {
        switch (data_ov020_02280274.resolveResult) {
        case 0x80:
            func_ov020_02238c34(effect->player, effect->slot, 3, 1);
            return 0x7f;
        case 0x7f:
            if (data_ov020_02282a4c.unk6E >= 2) {
                Ov020_TryDestroyFirstTarget(effect);
            }
            return 0;
        }
    }
    return 0;
}
