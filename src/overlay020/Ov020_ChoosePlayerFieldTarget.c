typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 unk2_1 : 11;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2c;
    int unkA30;
    int unkA34;
} Unk_0228204c;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_0221e32c(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern int func_ov020_0222c4dc(void);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);

int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.unk4b0) {
    case 0:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        func_ov020_0221e32c(effect, previous);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unkA2c,
                    data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            return 1;
        }
        data_ov020_02280274.unk4b0--;
        return 0;
    }
    return 1;
}
