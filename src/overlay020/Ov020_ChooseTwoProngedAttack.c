#include "game/ov020_effect.h"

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
} Ov020EffectView;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];

extern int func_ov020_022507bc(Ov020Effect *effect, int player, int unk2, int unk3, int skipSlot);
/* text is a text number or the address of a string */
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int func_ov020_0221ccc0(Ov020EffectView *effect, int player, int slot);
extern int func_ov020_0222c4dc(void);

int Ov020_ChooseTwoProngedAttack(Ov020EffectView *effect) {
    int first, slot;

    if (gOv020_PlayerTypes[effect->player] == 1) {
        effect->choiceCount = effect->targetCount = 0;
        first = func_ov020_022507bc((Ov020Effect *)effect, effect->player, -1, -1, -1);
        if (first < 0) {
            return 1;
        }
        Ov020_AddTarget((Ov020Effect *)effect, effect->player, first);
        slot = func_ov020_022507bc((Ov020Effect *)effect, effect->player, -1, -1, first);
        if (slot < 0) {
            return 1;
        }
        Ov020_AddTarget((Ov020Effect *)effect, effect->player, slot);
        slot = func_ov020_022507bc((Ov020Effect *)effect, 1 - effect->player, 1, 0, -1);
        if (slot < 0) {
            return 1;
        }
        Ov020_AddTarget((Ov020Effect *)effect, 1 - effect->player, slot);
        return 1;
    }
    switch (data_ov020_02280274.choiceState) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x82);
        func_ov020_0222c53c(func_ov020_0221ccc0);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        func_ov020_021b8a00(effect->player, 0x83);
        func_ov020_0222c53c(func_ov020_0221ccc0);
        data_ov020_02280274.choiceState++;
        return 0;
    case 4:
        func_ov020_021b8a00(effect->player, 0x84);
        func_ov020_0222c53c(func_ov020_0221ccc0);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget((Ov020Effect *)effect, data_ov020_0228204c.unka2c, data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34);
            data_ov020_02280274.choiceState++;
            return 0;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    }
    return 1;
}
