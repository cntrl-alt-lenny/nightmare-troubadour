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

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;

extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseEquipTarget(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category == 2) {
        return 1;
    }
    if (gOv020_PlayerTypes[effect->player] == 1) {
        return func_ov020_0224e4dc(effect, previous, 0x10d3);
    }
    if (data_ov020_02280274.unk4b0 == 0) {
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        func_ov020_021b8a00(effect->player, 0x65);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.unk4b0++;
        return 0;
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
