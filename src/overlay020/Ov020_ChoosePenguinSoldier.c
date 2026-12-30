typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
    u8 padA08[0xa2c - 0xa08];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int func_ov020_02245108(int player, int target, int slot, int a, int b);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);

int Ov020_ChoosePenguinSoldier(Ov020Effect *effect) {
    if (gOv020_PlayerTypes[effect->player] == 1) {
        int count = 0;
        int previous = -1;

        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
            return -1;
        }
        if (effect->id == func_ov020_021ca8b8(effect->player, effect->slot)->unk0) {
            Ov020_AddTarget(effect, effect->player, effect->slot);
            count++;
        }
        for (; count < 2; count++) {
            previous = func_ov020_02245108(effect->player, 1 - effect->player, previous, 1, 1);
            if (previous > -1 && Ov020_EffectFitsSlot(effect, 1 - effect->player, previous)) {
                Ov020_AddTarget(effect, 1 - effect->player, previous);
            }
        }
        return 1;
    }
    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountFittingSlots(effect) == 0) {
            return -1;
        }
        Ov020_AskYesNo(0x73);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.unkA04 == 0) {
            return -1;
        }
        func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unkA2C,
                    data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            if (Ov020_CountFittingSlots(effect) == 1) {
                return 1;
            }
            data_ov020_02280274.choiceState++;
            return 0;
        }
        data_ov020_02280274.choiceState -= 2;
        return 0;
    case 3:
        Ov020_AskYesNo(0x75);
        data_ov020_02280274.choiceState++;
        return 0;
    case 4:
        if (data_ov020_0228204c.unkA04 == 0) {
            return 1;
        }
        func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        data_ov020_02280274.choiceState++;
        return 0;
    case 5:
        if (func_ov020_0222c4dc()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unkA2C,
                    data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            return 1;
        }
        data_ov020_02280274.choiceState -= 2;
        return 0;
    }
    return 0;
}
