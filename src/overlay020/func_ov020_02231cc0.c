typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int player;
    int other;
    int direct;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int slot;
    int targetSlot;
} Ov020Battle;

typedef struct {
    u8 pad0[0x9ec];
    int unk9EC;
    u32 unk9F0;
    u8 pad9F4[0xa04 - 0x9f4];
    int unkA04;
    u8 padA08[0xa18 - 0xa08];
    int unkA18;
    int unkA1C;
    int unkA20;
    u8 padA24[0xa30 - 0xa24];
    int unkA30;
    int unkA34;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x3c];
    int unk3C;
    u8 pad40[0x4c - 0x40];
    int unk4C;
} Ov020AiState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

typedef int (*TargetFilter)(int player, int area, int index);

extern Unk_0228204c data_ov020_0228204c;
extern Ov020Battle gOv020_Battle;
extern int gOv020_PlayerTypes[];
extern Ov020AiState data_ov020_0227f858;
extern Unk_02282a4c data_ov020_02282a4c;

extern int func_ov020_02233034(int player, int slot);
extern int func_ov020_02248f68(int player, int attackerSlot, int mandatory);
extern int Ov020_AskYesNo(int text);
extern void Ov020_CancelAttackSelection(int player, int slot);
extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov020_IsLastTurnBattle(void);
extern int func_ov020_02235e28(int player);
extern int Ov020_IsUnaffectedBySpell(int player, int slot, int opposing);
extern int func_ov020_021bcadc(int player, int sourceId);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern int func_ov020_021c0b0c(int player, int slot);
extern int Ov020_CountAttackTargets(int a, int b);
extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_RequestChooseEffectTarget(int player, int effectId, int value);
extern int func_ov020_022331a0(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern void func_ov020_0222c570(TargetFilter filter);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov020_FilterAttackTarget(int player, int area, int index);

int func_ov020_02231cc0(int player) {
    int i;
    int target;
    int mandatory;
    int other = 1 - player;

    gOv020_Battle.other = other;

    switch (data_ov020_0228204c.unk9F0) {
    case 0:
        if (gOv020_Battle.unk18 != 0) {
            if (func_ov020_02233034(player, gOv020_Battle.slot) == 0) {
                data_ov020_0228204c.unkA04 = 1;
            } else if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0228204c.unkA04 = func_ov020_02248f68(player, gOv020_Battle.slot, 0);
            } else {
                Ov020_AskYesNo(0xdf);
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;

    case 1:
        if (gOv020_Battle.unk18 != 0 && data_ov020_0228204c.unkA04 == 0) {
            Ov020_CancelAttackSelection(player, gOv020_Battle.slot);
            return 0;
        }
        if (Ov020_CanAttackDirectlyWithoutBlockers(player, gOv020_Battle.slot) != 0) {
            gOv020_Battle.direct = 1;
            data_ov020_0228204c.unk9F0 = 5;
            return 0;
        }
        if (Ov020_IsLastTurnBattle() != 0) {
            target = func_ov020_02235e28(other);
            if (target >= 0) {
                gOv020_Battle.targetSlot = target;
                data_ov020_0228204c.unk9F0 = 5;
                return 0;
            }
            data_ov020_0228204c.unk9EC = 1;
            data_ov020_0228204c.unk9F0 = 0;
            return 0;
        }
        if (Ov020_IsUnaffectedBySpell(player, gOv020_Battle.slot, 1) == 0 &&
                func_ov020_021bcadc(other, 0x1318) > 0) {
            Ov020_QueueShowActiveCardEffects(other, 0x1318);
            if (func_ov020_021bcadc(other, 0x1318) == 1) {
                for (i = 0; i < 5; i++) {
                    if (func_ov020_021bce70(other, i, 0x1318) != 0) {
                        break;
                    }
                }
                gOv020_Battle.targetSlot = i;
                data_ov020_0228204c.unk9F0 = 5;
                return 0;
            }
            data_ov020_0228204c.unk9F0 = 3;
            return 0;
        }
        switch (func_ov020_021c0b0c(player, gOv020_Battle.slot)) {
        case 2:
            gOv020_Battle.direct = 1;
            data_ov020_0228204c.unk9F0 = 5;
            return 0;
        case 1:
            if (Ov020_CountAttackTargets(player, gOv020_Battle.slot) != 0) {
                if (func_ov020_021c45c8(other, 0x139c) != 0) {
                    Ov020_QueueShowActiveCardEffects(other, 0x139c);
                    Ov020_RequestCardPrompt(other, 0x139c);
                    data_ov020_0228204c.unk9F0 = 10;
                    return 0;
                }
                if (Ov020_SlotHasEffect(other, 0xb, 0x177a) != 0) {
                    Ov020_RequestCardPrompt(other, 0x139c);
                    data_ov020_0228204c.unk9F0 = 10;
                    return 0;
                }
            }
            if (gOv020_PlayerTypes[player] == 1) {
                gOv020_Battle.direct = 1;
                data_ov020_0228204c.unk9F0 = 5;
                return 0;
            }
            Ov020_AskYesNo(0xe1);
            data_ov020_0228204c.unk9F0 = 2;
            return 0;
        }
        data_ov020_0228204c.unk9F0 = 3;
        return 0;

    case 2:
        if (data_ov020_0228204c.unkA04 != 0) {
            gOv020_Battle.direct = 1;
            data_ov020_0228204c.unk9F0 = 5;
            return 0;
        }
        data_ov020_0228204c.unk9F0++;
        return 0;

    case 3:
        if (Ov020_CountAttackTargets(player, gOv020_Battle.slot) >= 2) {
            if (func_ov020_021c45c8(other, 0x139c) != 0) {
                Ov020_QueueShowActiveCardEffects(other, 0x139c);
                Ov020_RequestChooseEffectTarget(other, 0x139c, gOv020_Battle.slot);
                data_ov020_0228204c.unk9F0 = 11;
                return 0;
            }
            if (Ov020_SlotHasEffect(other, 0xb, 0x177a) != 0) {
                Ov020_RequestChooseEffectTarget(other, 0x139c, gOv020_Battle.slot);
                data_ov020_0228204c.unk9F0 = 11;
                return 0;
            }
        }
        if (gOv020_PlayerTypes[player] == 1) {
            if (gOv020_Battle.unk18 != 0) {
                mandatory = func_ov020_02233034(player, gOv020_Battle.slot) == 0;
            } else {
                mandatory = func_ov020_022331a0(player) == 0;
            }
            if (func_ov020_02248f68(player, gOv020_Battle.slot, mandatory) != 0) {
                if (data_ov020_0227f858.unk3C != 0) {
                    gOv020_Battle.direct = 1;
                    data_ov020_0228204c.unk9F0 = 5;
                    return 0;
                }
                gOv020_Battle.targetSlot = data_ov020_0227f858.unk4C;
                Ov020_QueueCommand((player ? 0x8000 : 0) | 0x18, gOv020_Battle.slot,
                        gOv020_Battle.targetSlot, gOv020_Battle.other);
                return 1;
            }
            Ov020_CancelAttackSelection(player, gOv020_Battle.slot);
            return 0;
        }
        Ov020_StartScreenCommand(10, 0, 0, 0);
        for (i = 0; i <= 4; i++) {
            if (Ov020_CanAttackMonster(player, gOv020_Battle.slot, other, i, 1) != 0) {
                Ov020_StartScreenCommand(7, other, i, 0);
                break;
            }
        }
        if (gOv020_Battle.unk18 != 0 && func_ov020_02233034(player, gOv020_Battle.slot) == 0 &&
                func_ov020_021c0b0c(player, gOv020_Battle.slot) != 1) {
            func_ov020_0222c570(Ov020_FilterAttackTarget);
        } else {
            func_ov020_0222c5a4(Ov020_FilterAttackTarget);
        }
        data_ov020_0228204c.unk9F0++;
        return 0;

    case 4:
        if (data_ov020_0228204c.unkA18 != 0) {
            if (data_ov020_0228204c.unkA20 == 0xb) {
                gOv020_Battle.targetSlot = data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34;
                data_ov020_0228204c.unk9F0++;
                return 0;
            }
            data_ov020_0228204c.unk9F0--;
        } else {
            if (gOv020_Battle.unk18 != 0) {
                data_ov020_0228204c.unk9F0 = 0;
                return 0;
            }
            Ov020_CancelAttackSelection(player, gOv020_Battle.slot);
        }
        return 0;

    case 5:
        Ov020_QueueRemoveSlotEffect(other, 0xb, 0x177a, 1);
        if (gOv020_Battle.direct != 0) {
            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x19, gOv020_Battle.slot, 1, 0);
            gOv020_Battle.targetSlot = 5;
            return 1;
        }
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x18, gOv020_Battle.slot,
                gOv020_Battle.targetSlot, gOv020_Battle.other);
        return 1;

    case 10:
        if (data_ov020_02282a4c.unk6c != 0) {
            gOv020_Battle.direct = 1;
            data_ov020_0228204c.unk9F0 = 5;
            return 0;
        }
        Ov020_RequestChooseEffectTarget(other, 0x139c, gOv020_Battle.slot);
        data_ov020_0228204c.unk9F0++;
        return 0;

    case 11:
        gOv020_Battle.targetSlot = (data_ov020_02282a4c.unk6c >> 8) & 0xff;
        data_ov020_0228204c.unk9F0 = 5;
        return 0;
    }
    return 1;
}
