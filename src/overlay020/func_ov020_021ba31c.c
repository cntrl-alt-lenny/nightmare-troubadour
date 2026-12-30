typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9B4[0x9c0 - 0x9b4];
    int winner;
    int unk9C4;
    int linked;
    u8 pad9CC[0x9d8 - 0x9cc];
    int duelStep;
    int unk9DC;
    int stepState;
} Unk_0228204c;

typedef struct {
    int randomSeed;
    int localPlayer;
    u8 pad8[0x1e4 - 8];
    int winner;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x24];
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    u8 pad38[0x7cc - 0x38];
} UnkPlayer;

typedef struct {
    int value;
    u8 pad4[0x7cc - 4];
} UnkPlayerField;

typedef struct {
    u8 pad0[0x808];
    int count;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x300];
    unsigned int unk300_0 : 5;
    unsigned int unk300_5 : 1;
    unsigned int unk300_6 : 26;
} Unk_0227ff30;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];
extern UnkPlayerField data_ov020_02281070[];
extern UnkPlayerField data_ov020_02281074[];
extern UnkPlayerField data_ov020_02281080[];
extern UnkCommandQueue gOv020_CommandQueue;
extern int gOv020_PlayerTypes[];
extern Unk_0227ff30 data_ov020_0227ff30;

extern int Ov020_IsPromptBusy(void);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);
extern int Ov020_ShowResultPrompt(void);

int func_ov020_021ba31c(void) {
    int player = gOv020_DuelInfo.localPlayer;

    if (Ov020_IsPromptBusy()) {
        return 0;
    }
    switch (data_ov020_0228204c.stepState) {
    case 0:
        if (data_ov020_0228204c.linked != 0 &&
                data_ov020_0228204c.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
            data_ov020_0228204c.stepState = 2;
            return 0;
        }
        if (data_ov020_0228104c[0].unk24 != 0 || data_ov020_0228104c[1].unk24 != 0) {
            Ov020_QueueCommand(
                    ((data_ov020_02281070[player & 1].value ? player : 1 - player) ? 0x8000 : 0) | 6,
                    0, 0, 0);
        }
        if (data_ov020_0228104c[0].unk28 != 0 || data_ov020_0228104c[1].unk28 != 0) {
            Ov020_QueueCommand(
                    ((data_ov020_02281074[player & 1].value ? player : 1 - player) ? 0x8000 : 0) | 7,
                    0, 0, 0);
        }
        if (data_ov020_0228104c[0].unk34 != 0 || data_ov020_0228104c[1].unk34 != 0) {
            Ov020_QueueCommand(
                    ((data_ov020_02281080[player & 1].value ? player : 1 - player) ? 0x8000 : 0) | 8,
                    0, 0, 0);
        }
        gOv020_DuelInfo.winner = data_ov020_0228204c.winner;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 5, data_ov020_0228204c.winner,
                data_ov020_0228104c[0].unk24 | (data_ov020_0228104c[0].unk28 << 1) |
                        (data_ov020_0228104c[0].unk30 << 2) | (data_ov020_0228104c[0].unk34 << 3),
                data_ov020_0228104c[1].unk24 | (data_ov020_0228104c[1].unk28 << 1) |
                        (data_ov020_0228104c[1].unk30 << 2) | (data_ov020_0228104c[1].unk34 << 3));
        data_ov020_0228204c.stepState++;
        break;
    case 1:
        if (gOv020_CommandQueue.count == 0) {
            if (data_ov020_0228204c.linked != 0) {
                Ov020_SendShortLinkMessage(2, (u16)data_ov020_0228204c.winner, 0, 0);
            }
            if (gOv020_PlayerTypes[player] != 1) {
                Ov020_ShowResultPrompt();
            }
            data_ov020_0228204c.stepState++;
        }
        break;
    case 2:
        if (data_ov020_0228204c.linked == 0 || data_ov020_0227ff30.unk300_5) {
            return 1;
        }
        break;
    }
    return 0;
}
