typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    char pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    char pad0[0xa04];
    int unkA04;
    char padA08[0x24];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot);

int Ov020_Choose7Completed(Ov020Effect *effect, Ov020Effect *previous) {
    if (gOv020_PlayerTypes[effect->player] == 1) {
        func_ov020_0224e4dc(effect, previous, 0x10d3);
        Ov020_AppendEffectChoice(effect, 1);
        return 1;
    }
    switch (data_ov020_02280274.choiceState) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x65);
        effect->choiceCount = effect->targetCount = 0;
        func_ov020_0222c53c(Ov020_FitsSlotEquipTarget);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unkA2C, data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            data_ov020_02280274.choiceState++;
            return 0;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    case 2:
        func_ov020_021b88fc(0x7f, 0x198, 0x199, 0, 0, 0xf);
        data_ov020_02280274.choiceState++;
        return 0;
    case 3:
        Ov020_AppendEffectChoice(effect, data_ov020_0228204c.unkA04 + 1);
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.unkA04);
        return 1;
    }
    return 0;
}
