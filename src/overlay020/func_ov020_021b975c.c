typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int randomSeed;
    int localPlayer;
    int playerType[2];
    int startingPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9a8];
    int unk9A8;
    u8 pad9AC[4];
    int turnPlayer;
    int unk9B4;
    u8 pad9B8[0x10];
    int unk9C8;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 0x4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern u16 data_ov020_0227fa48[];
extern u16 data_ov020_0227fb30[];

extern void func_ov020_021b9914(void);
extern void func_ov020_021bf3cc(int player, void *deck);
extern void func_ov020_021bfaa0(int player);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void Ov020_QueueStoredCommands(int allCommands);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_021b975c(void) {
    func_ov020_021b9914();
    data_ov020_0228104c[0].unk0 = 8000;
    data_ov020_0228104c[1].unk0 = 8000;
    func_ov020_021bf3cc(0, data_ov020_0227fa48);
    func_ov020_021bf3cc(1, data_ov020_0227fb30);
    data_ov020_0228204c.unk9A8 = gOv020_DuelInfo.randomSeed;
    func_ov020_021bfaa0(gOv020_DuelInfo.startingPlayer);
    func_ov020_021bfaa0(1 - gOv020_DuelInfo.startingPlayer);
    Ov020_StartScreenCommand(13, 0, data_ov020_0228104c[0].unk0, 0);
    Ov020_StartScreenCommand(13, 1, data_ov020_0228104c[1].unk0, 0);
    Ov020_StartScreenCommand(20, 0, 13, 0);
    Ov020_StartScreenCommand(20, 1, 13, 0);
    Ov020_StartScreenCommand(20, 0, 12, 0);
    Ov020_StartScreenCommand(20, 1, 12, 0);
    data_ov020_0228204c.turnPlayer = gOv020_DuelInfo.startingPlayer;
    if (gOv020_DuelInfo.playerType[0] == 3) {
        Ov020_QueueStoredCommands(0);
    } else if (data_ov020_0228204c.unk9C8 == 0
            || gOv020_DuelInfo.startingPlayer != (gOv020_DuelInfo.localPlayer ^ 1)) {
        Ov020_QueueCommand(1, 0, 0, 0);
        Ov020_QueueCommand((data_ov020_0228204c.turnPlayer ? 0x8000 : 0) | 0x53, 0, 5, 0);
        Ov020_QueueCommand(((1 - data_ov020_0228204c.turnPlayer) ? 0x8000 : 0) | 0x53, 0, 5, 0);
    }
    return 1;
}
