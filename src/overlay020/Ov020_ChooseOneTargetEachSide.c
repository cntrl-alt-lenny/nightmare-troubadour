#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020EffectView;

typedef int (*TargetFilter)(Ov020EffectView *effect, int player, int slot);

typedef struct {
    char pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    char pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CanActivateWithTargetsOnBothSides(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_022507bc(Ov020Effect *effect, int player, int unk2, int unk3, int skipSlot);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int func_ov020_0221aab0(Ov020EffectView *effect, int player, int slot);

int Ov020_ChooseOneTargetEachSide(Ov020EffectView *effect, Ov020EffectView *previous) {
    int slot;

    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->choiceCount = effect->unk4_13 = 0;
        if (Ov020_CanActivateWithTargetsOnBothSides((Ov020Effect *)effect, (Ov020Effect *)previous) == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            slot = func_ov020_022507bc((Ov020Effect *)effect, 1 - effect->player, 1, 1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot((Ov020Effect *)effect, 1 - effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov020_AddTarget((Ov020Effect *)effect, 1 - effect->player, slot);
            slot = func_ov020_022507bc((Ov020Effect *)effect, effect->player, -1, -1, -1);
            if (slot < 0) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot((Ov020Effect *)effect, effect->player, slot) != 0) {
                        break;
                    }
                }
            }
            Ov020_AddTarget((Ov020Effect *)effect, effect->player, slot);
            return 1;
        }
        func_ov020_021b8a00(effect->player, 0x94);
        func_ov020_0222c53c(func_ov020_0221aab0);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        func_ov020_021b8a00(effect->player, 0x95);
        func_ov020_0222c53c(func_ov020_0221aab0);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
    case 3:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget((Ov020Effect *)effect, data_ov020_0228204c.unkA2C, data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            data_ov020_02280274.choiceState++;
            return 0;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    default:
        return 1;
    }
}
