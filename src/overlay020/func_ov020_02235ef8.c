typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x9b8 - 0x9b4];
    int unk9B8;
    u8 pad9BC[0x9c4 - 0x9bc];
    int unk9C4;
    u8 pad9C8[0x9e0 - 0x9c8];
    u32 unk9E0;
    u8 pad9E4[0x9ec - 0x9e4];
    int unk9EC;
    u8 pad9F0[0x9f4 - 0x9f0];
    int unk9F4;
    u8 pad9F8[0xa04 - 0x9f8];
    int unkA04;
    u8 padA08[0xa18 - 0xa08];
    int unkA18;
    int unkA1C;
    int unkA20;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x60 - 0x4];
} Ov020AiState;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020AiState data_ov020_0227f858;
extern int gOv020_PlayerTypes[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_022553a8(void);
extern void func_ov020_0222c5d8(int kind);
extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_022331a0(int player);
extern int Ov020_AskForPhase(int phases);
extern void func_ov020_02220e5c(int event, u32 details);
extern int func_ov020_0222d8b4(int player);

int func_ov020_02235ef8(void) {
    int player = data_ov020_0228204c.unk9B0;
    int skipBoth = (func_ov020_021ca8b8(player, 0xb)->unk14 >> 23) & 1;
    int skipFirst = Ov020_SlotHasEffect(player, 0xb, 0x13b1);

    switch (data_ov020_0228204c.unk9E0) {
    case 0:
        if (skipBoth != 0) {
            return 1;
        }
        if (skipFirst != 0) {
            data_ov020_0228204c.unk9E0 = 10;
            return 0;
        }
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xd, 0, 0, 0);
        data_ov020_0228204c.unkA18 = 0;
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 1:
        if (data_ov020_0228204c.unk9C4 != 0) {
            func_ov020_021b8a00(player, 5);
        }
        data_ov020_0228204c.unk9E0++;
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            return func_ov020_022553a8();
        }
        func_ov020_0222c5d8(2);
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 3:
        if (data_ov020_0228204c.unkA18 != 0) {
            data_ov020_0228204c.unkA1C = 1;
            data_ov020_0228204c.unk9E0--;
            return 0;
        }
        switch (data_ov020_0228204c.unkA20 - 0xd) {
        case 3:
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0228204c.unk9F4 = 0;
                data_ov020_0228204c.unk9EC = 0;
                data_ov020_0228204c.unk9E0 = 0x15;
                return 0;
            }
            break;
        case 5:
            if (func_ov020_022331a0(player) != 0) {
                return 1;
            }
            break;
        }
        {
            int endMask = func_ov020_022331a0(player) != 0 ? 0x20 : 0;
            int phaseMask = Ov020_CanStillEnterBattlePhase(player) != 0 ? 8 : 0;

            phaseMask |= 1 << data_ov020_0228204c.unk9B8;
            phaseMask |= endMask;
            Ov020_AskForPhase(phaseMask);
        }
        data_ov020_0228204c.unk9E0 = 0x14;
        return 0;
    case 10:
        if (gOv020_PlayerTypes[player] == 1) {
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0228204c.unkA04 = 3;
                data_ov020_0227f858.unk0 = 4;
            } else {
                data_ov020_0228204c.unkA04 = 5;
            }
            data_ov020_0228204c.unk9E0 = 0x14;
        } else {
            func_ov020_021b8a00(player, 0x135);
            data_ov020_0228204c.unk9E0++;
        }
        return 0;
    case 11:
        {
            int endMask = func_ov020_022331a0(player) != 0 ? 0x20 : 0;
            int phaseMask = Ov020_CanStillEnterBattlePhase(player) != 0 ? 8 : 0;

            phaseMask |= endMask;
            Ov020_AskForPhase(phaseMask);
        }
        data_ov020_0228204c.unk9E0 = 0x14;
        return 0;
    case 20:
        switch (data_ov020_0228204c.unkA04) {
        case 3:
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0228204c.unk9F4 = 0;
                data_ov020_0228204c.unk9EC = 0;
                data_ov020_0228204c.unk9E0++;
                return 0;
            }
            break;
        case 5:
            data_ov020_0228204c.unk9E0 = 30;
            return 0;
        }
        data_ov020_0228204c.unk9E0 = 2;
        return 0;
    case 21:
        func_ov020_02220e5c(3, 0);
        data_ov020_0228204c.unk9E0++;
        return 0;
    case 22:
        if (func_ov020_0222d8b4(player) != 0) {
            if (data_ov020_0228204c.unk9F4 != 0) {
                return 1;
            }
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xf, 0, 0, 0);
            data_ov020_0228204c.unk9E0 = 2;
        }
        return 0;
    case 30:
        func_ov020_02220e5c(4, 0);
        return 1;
    }
    return 0;
}
