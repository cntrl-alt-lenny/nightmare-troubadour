typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int randomSeed;
    int localPlayer;
    int playerType[2];
    int startingPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9B4[0x14];
    int unk9C8;
    u8 pad9CC[4];
    int unk9D0;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 5;
    u32 unk300_5 : 1;
    u32 unk300_6 : 26;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer unk0[2];
    u8 padF98[0xc];
    int unkFA4;
} Unk_0228104c;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_0227ff30 data_ov020_0227ff30;
extern Unk_0228104c data_ov020_0228104c;
extern int gOv020_PlayerTypes[];

extern int Ov020_IsAtEndOfStoredCommandsStub(void);
extern int Ov020_IsPromptBusy(void);
extern int func_ov020_021bb174(void);
extern int func_ov020_02239144(void);
extern int func_ov020_02241628(void);
extern int func_ov020_021baf0c(void);
extern int func_ov020_021ddc38(void);
extern int func_ov020_022285e0(void);
extern int func_ov020_021ba614(void);
extern int func_ov020_0223883c(void);
extern int func_ov020_021ba220(void);

int func_ov020_021ba0fc(void) {
    int busy;
    int firstPlayerType = gOv020_DuelInfo.playerType[0];
    int turnPlayer = data_ov020_0228204c.turnPlayer;

    if (firstPlayerType == 3) {
        return Ov020_IsAtEndOfStoredCommandsStub();
    }
    if ((data_ov020_0228204c.unk9C8 != 0 && data_ov020_0227ff30.unk300_5)
            || data_ov020_0228104c.unkFA4 != 0) {
        return 1;
    }

    busy = Ov020_IsPromptBusy();
    if (busy == 0) {
        busy = func_ov020_021bb174();
    }
    if (busy == 0) {
        busy = func_ov020_02239144();
    }
    if (busy == 0) {
        busy = func_ov020_02241628();
    }
    if (busy == 0) {
        busy = func_ov020_021baf0c();
    }
    if (busy == 0) {
        busy = func_ov020_021ddc38();
    }
    if (busy == 0) {
        busy = func_ov020_022285e0();
    }

    data_ov020_0228204c.unk9D0 = (busy == 0);
    if (busy != 0) {
        return 0;
    }
    if (func_ov020_021ba614() != 0) {
        return 1;
    }
    if (gOv020_PlayerTypes[turnPlayer] == 2) {
        func_ov020_0223883c();
    } else {
        func_ov020_021ba220();
    }
    return 0;
}
