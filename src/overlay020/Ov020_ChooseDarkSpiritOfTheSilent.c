typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    int player;
    u8 pad4[0x18];
    int slot;
} Ov020Battle;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Ov020Battle gOv020_Battle;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_0221e32c(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseDarkSpiritOfTheSilent(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.unk4b0) {
    case 0:
        Ov020_AddTarget(effect, gOv020_Battle.player, gOv020_Battle.slot);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            return func_ov020_0224e4dc(effect, previous, effect->id);
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        func_ov020_0221e32c(effect, previous);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.unk4b0++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unka2c,
                    data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34);
            data_ov020_02280274.unk4b0++;
            return 0;
        }
        data_ov020_02280274.unk4b0--;
        return 0;
    default:
        return 1;
    }
}
