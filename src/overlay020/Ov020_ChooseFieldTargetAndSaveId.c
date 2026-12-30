typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(int value);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ChooseFieldTargetAndSaveId(Ov020Effect *effect, Ov020Effect *previous) {
    int side;
    int slot;

    if (gOv020_PlayerTypes[effect->player] == 1) {
        return func_ov020_0224e4dc(effect, previous, 0);
    }
    if (data_ov020_02280274.choiceState == 0) {
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountFittingSlots(effect) > 1) {
            func_ov020_021b8a00(effect->player, 0x10f);
            func_ov020_0222c53c((int)Ov020_EffectFitsSlot);
            data_ov020_02280274.choiceState++;
        } else {
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot(effect, side, slot) != 0) {
                        Ov020_AddTarget(effect, side, slot);
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
