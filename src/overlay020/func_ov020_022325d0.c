typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x9ec];
    int unk9EC;
    int unk9F0;
    int unk9F4;
    u8 pad9F8[0xc];
    int unkA04;
    u8 padA08[0x10];
    int unkA18;
    int unkA1C;
    int unkA20;
    u8 padA24[0xc];
    int unkA30;
    int unkA34;
} Unk_0228204c;

typedef struct {
    int player;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int slot;
} Ov020Battle;

typedef struct {
    u8 pad0[0x48];
    int unk48;
} Ov020AiState;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020Battle gOv020_Battle;
extern int gOv020_PlayerTypes[];
extern Ov020AiState data_ov020_0227f858;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_IsLastTurnBattle(void);
extern int func_ov020_02235e90(int player);
extern int func_ov020_02235e28(int player);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern int func_ov020_022331a0(int player);
extern int func_ov020_02248f9c(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_0222c5d8(int kind);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_AskYesNo(int text);
extern int Ov020_AskForPhase(int phases);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int func_ov020_022325d0(int player) {
    int slot;
    int targetSlot;
    int attackerSlot;
    int other;

    gOv020_Battle.player = player;

    switch (data_ov020_0228204c.unk9F0) {
    case 0:
        gOv020_Battle.unk8 = 0;
        gOv020_Battle.unk14 = 0;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x14, 0, 0, 0);
        data_ov020_0228204c.unk9F0++;
        return 0;

    case 1:
        if (Ov020_IsLastTurnBattle() != 0) {
            attackerSlot = func_ov020_02235e90(player);
            other = 1 - player;
            targetSlot = func_ov020_02235e28(other);
            if (attackerSlot >= 0 && targetSlot >= 0 &&
                    func_ov020_021c2248(player, attackerSlot, 1) != 0 &&
                    Ov020_CanAttackMonster(player, attackerSlot, other, targetSlot, 1) != 0) {
                gOv020_Battle.slot = func_ov020_02235e90(player);
                gOv020_Battle.unk10 = 0;
                gOv020_Battle.unkC = 0;
                return 1;
            }
            data_ov020_0228204c.unk9EC = 0xc;
            data_ov020_0228204c.unk9F0 = 0;
            data_ov020_0228204c.unk9F4 = 0;
            return 0;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            if (func_ov020_02248f9c(player, func_ov020_022331a0(player) == 0) != 0) {
                gOv020_Battle.slot = data_ov020_0227f858.unk48;
                gOv020_Battle.unk10 = 0;
                gOv020_Battle.unkC = 0;
                gOv020_Battle.unk18 = 0;
                return 1;
            }
            data_ov020_0228204c.unk9EC = 0xc;
            data_ov020_0228204c.unk9F0 = 0;
            return 0;
        }
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021c2248(player, slot, 1) != 0) {
                Ov020_StartScreenCommand(7, player, slot, 0);
                break;
            }
        }
        func_ov020_0222c5d8(3);
        data_ov020_0228204c.unk9F0++;
        return 0;

    case 2:
        if (data_ov020_0228204c.unkA18 != 0) {
            if (data_ov020_0228204c.unkA20 == 0) {
                gOv020_Battle.slot = data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34;
                gOv020_Battle.unk10 = 0;
                gOv020_Battle.unkC = 0;
                gOv020_Battle.unk18 = 0;
                Ov020_StartScreenCommand(0xb, gOv020_Battle.slot, 1 - player, -1);
                return 1;
            }
            data_ov020_0228204c.unkA1C = 1;
            data_ov020_0228204c.unk9F0--;
        } else {
            if (func_ov020_022331a0(player) != 0) {
                if (Ov020_SlotHasEffect(player, 0xb, 0x11ed) != 0) {
                    Ov020_AskYesNo(0xdd);
                    data_ov020_0228204c.unk9F0++;
                    return 0;
                }
                switch (data_ov020_0228204c.unkA20 - 0xd) {
                case 4:
                    data_ov020_0228204c.unk9EC = 0xc;
                    data_ov020_0228204c.unk9F0 = 0;
                    data_ov020_0228204c.unk9F4 = 0;
                    return 0;
                case 5:
                    data_ov020_0228204c.unk9EC = 0xc;
                    data_ov020_0228204c.unk9F0 = 0;
                    data_ov020_0228204c.unk9F4 = 1;
                    return 0;
                }
            }
            data_ov020_0228204c.unk9F0++;
            data_ov020_0228204c.unkA04 = 0;
            return 0;
        }
        return 0;

    case 3:
        if (data_ov020_0228204c.unkA04 != 0) {
            data_ov020_0228204c.unk9EC = 0xc;
            data_ov020_0228204c.unk9F0 = 0;
            data_ov020_0228204c.unk9F4 = 0;
            return 0;
        }
        Ov020_AskForPhase(func_ov020_022331a0(player) != 0 ? 0x38 : 8);
        data_ov020_0228204c.unk9F0++;
        return 0;

    case 4:
        switch (data_ov020_0228204c.unkA04) {
        case 4:
            data_ov020_0228204c.unk9EC = 0xc;
            data_ov020_0228204c.unk9F0 = 0;
            data_ov020_0228204c.unk9F4 = 0;
            Ov020_QueueRemoveSlotEffect(player, 0xb, 0x11ed, 1);
            return 0;
        case 5:
            data_ov020_0228204c.unk9EC = 0xc;
            data_ov020_0228204c.unk9F0 = 0;
            data_ov020_0228204c.unk9F4 = 1;
            return 0;
        default:
            data_ov020_0228204c.unk9F0 = 1;
            return 0;
        }
    }
    return 0;
}
