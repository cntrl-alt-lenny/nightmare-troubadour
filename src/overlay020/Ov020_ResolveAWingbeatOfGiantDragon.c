typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[5];
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
extern int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveAWingbeatOfGiantDragon(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x6e);
        func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (func_ov020_0222c4dc() != 0) {
            if (Ov020_ReturnSlotToHand(effect, data_ov020_0228204c.unkA2C,
                                       data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34) != 0) {
                return 0x7e;
            }
            return 0;
        }
        return 0x80;
    case 0x7e:
        effect->targets[1] = 1;
        Ov020_ResolveDestroyFittingSlots(effect, previous);
        return 0;
    }
    return 0;
}
