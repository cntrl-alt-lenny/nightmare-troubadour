typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Ov020Effect {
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

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
    int unk4b4;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 dialogResult;
    u8 padA08[0xa2c - 0xa08];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c9d34(int player);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern UnkCard *func_ov020_021b9a04(int index);
extern void func_ov020_021d45b4(int player, int area, int value);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int func_ov020_0222c4dc(void);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int func_ov020_0221c96c(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseGraveRemovalTargets(Ov020Effect *effect) {
    u32 i;
    UnkCard *chosen;
    int hasEffect = Ov020_SlotHasEffect(effect->player, 11, 0x14a0);
    int limit = 0;

    switch (effect->id) {
    case 0x1515:
        limit = 1;
        break;
    case 0x12ed:
    case 0x1480:
        limit = 2;
        break;
    case 0x12f9:
        limit = 5;
        break;
    }
    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (func_ov020_021c9d34(effect->player) == 0) {
            return 1;
        }
        if (hasEffect) {
            if (Ov020_CountMonsters(effect->player) == 0) {
                return 1;
            }
        } else if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 1;
        }
        if (effect->id != 0x1480) {
            data_ov020_0228204c.dialogResult = 1;
        } else if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = hasEffect == 0;
        } else {
            Ov020_AskYesNo(0x4f);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 1;
        }
        data_ov020_02280274.unk4b4 = 0;
        if (hasEffect) {
            Ov020_QueueShowCardEffect(effect->player, 0x14a0);
            func_ov020_021b8a00(effect->player, 0x50);
            data_ov020_02280274.choiceState = 10;
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] != 1) {
            func_ov020_021b8a00(effect->player, 0x56);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        func_ov020_021b9ef0(effect->player, (limit < 32 ? limit : 32) + 0x27, effect->id, 0);
        data_ov020_02280274.choiceState++;
        return 0;
    case 3:
        for (i = 0; i < data_ov020_0228204c.dialogResult; i++) {
            chosen = func_ov020_021b9a04(i + 1);
            func_ov020_021d45b4(chosen->player, 14, chosen->player + chosen->index * 2);
            Ov020_AppendEffectChoice(effect, chosen->player + chosen->index * 2);
        }
        return 1;
    case 10:
        if (Ov020_CountSlotsWhere(effect, func_ov020_0221c96c) <= effect->choiceCount) {
            return 1;
        }
        func_ov020_0222c53c(func_ov020_0221c96c);
        data_ov020_02280274.choiceState++;
        return 0;
    case 11:
        if (func_ov020_0222c4dc()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unkA2C,
                    data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            if (++data_ov020_02280274.unk4b4 == limit) {
                return 1;
            }
        } else if (data_ov020_02280274.unk4b4 != 0 || effect->id == 0x1480) {
            return 1;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    }
    return 1;
}
