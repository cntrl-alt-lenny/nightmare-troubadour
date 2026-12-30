#include "game/ov020_card_word.h"

typedef struct Ov020Effect {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4;
    u16 unk6;
    u16 targets[6];
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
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

extern int Ov020_CanActivateRemoveMonstersByLevel(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_AskYesNo(int text);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonstersInGrave(int player);
extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern void func_ov020_021b9a54(int order);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021d4874(int player, UnkCard *card, int opposing);
extern int Ov020_CountMonsters(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int func_ov020_021eb378(Ov020Effect *effect, int player, int slot);

/* targets[0] holds whether to remove monsters, targets[1] how many. */
int Ov020_StartSkullLair(Ov020Effect *effect, Ov020Effect *previous) {
    int limit, n;
    int low, high;
    int p, s, found;
    u32 id;
    int value;

    switch (data_ov020_02280274.startState) {
    case 0:
        if (effect->category == 3) {
            data_ov020_0228204c.dialogResult = 1;
        } else if (Ov020_CanActivateRemoveMonstersByLevel(effect, previous) == 2) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_AskYesNo(0x10e);
            }
        } else {
            data_ov020_0228204c.dialogResult = 0;
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        effect->targets[0] = data_ov020_0228204c.dialogResult;
        if (data_ov020_0228204c.dialogResult == 0) {
            return 1;
        }
        data_ov020_02280274.startState++;
        return 0;
    }
    if (Ov020_SlotHasEffect(effect->player, 11, 0x14a0) == 0) {
        switch (data_ov020_02280274.startState) {
        case 2:
            if (gOv020_PlayerTypes[effect->player] == 1) {
                if (Ov020_CountMonstersInGrave(effect->player) > 12) {
                    n = 12;
                } else {
                    n = Ov020_CountMonstersInGrave(effect->player);
                }
                for (limit = n; limit > 0; limit--) {
                    effect->targets[1] = limit;
                    if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                        break;
                    }
                }
                if (limit == 0) {
                    for (limit = 1; limit <= n; limit++) {
                        effect->targets[1] = limit;
                        if (Ov020_CountFittingSlotsOf(effect, effect->player) != 0) {
                            break;
                        }
                    }
                }
                data_ov020_0228204c.dialogResult = limit;
                data_ov020_02280274.startState = 5;
                data_ov020_02280274.unk4b4 = 0;
                return 0;
            }
            func_ov020_021b8a00(effect->player, 0xa4);
            data_ov020_02280274.startState++;
            return 0;
        case 3:
            func_ov020_021b9ef0(effect->player, 0x33, effect->id, 0);
            data_ov020_02280274.startState++;
            return 0;
        case 4:
            effect->targets[1] = data_ov020_0228204c.dialogResult;
            if (Ov020_CountFittingSlots(effect) == 0) {
                data_ov020_02280274.startState--;
                return 0;
            }
            data_ov020_02280274.startState++;
            data_ov020_02280274.unk4b4 = 0;
            return 0;
        case 5:
            if ((u32)data_ov020_02280274.unk4b4 < data_ov020_0228204c.dialogResult) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    Ov020_AiChooseOneListCard(effect->player, effect->id, 0);
                } else {
                    func_ov020_021b9a54(data_ov020_02280274.unk4b4 + 1);
                }
                func_ov020_021d4874(effect->player, (UnkCard *)Ov020_GetChosenListCard(), 0);
                data_ov020_02280274.unk4b4++;
                return 0;
            }
            break;
        }
    } else {
        switch (data_ov020_02280274.startState) {
        case 2:
            func_ov020_021b8a00(effect->player, 0xa4);
            data_ov020_02280274.startState++;
            data_ov020_02280274.unk4b4 = 0;
            return 0;
        case 3:
            if (Ov020_CountMonsters(effect->player) == 0) {
                data_ov020_02280274.startState = 5;
                return 0;
            }
            low = data_ov020_02280274.unk4b4;
            high = low + Ov020_CountMonsters(effect->player);
            found = 0;
            for (p = 0; p < 2; p++) {
                for (s = 0; s < 5; s++) {
                    id = func_ov020_021ca8b8(p, s)->id;
                    value = func_ov020_021c6c60(p, s);
                    if (id != 0 && value > low && value <= high) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found == 0) {
                data_ov020_02280274.startState = 5;
                return 0;
            }
            func_ov020_0222c53c(func_ov020_021eb378);
            data_ov020_02280274.startState++;
            return 0;
        case 4:
            if (func_ov020_0222c4dc() != 0) {
                Ov020_RemoveSlotFromPlay(effect, data_ov020_0228204c.unkA2C,
                        data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34, 0);
                data_ov020_02280274.unk4b4++;
                data_ov020_02280274.startState--;
            } else if (data_ov020_02280274.unk4b4 == 0) {
                data_ov020_02280274.startState = 0;
            } else {
                effect->targets[1] = data_ov020_02280274.unk4b4;
                if (Ov020_CountFittingSlots(effect) != 0) {
                    data_ov020_02280274.startState++;
                }
            }
            return 0;
        case 5:
            effect->targets[1] = data_ov020_02280274.unk4b4;
            data_ov020_02280274.startState++;
            return 0;
        }
    }
    return 1;
}
