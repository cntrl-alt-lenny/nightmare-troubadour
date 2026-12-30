typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 0x4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
} Unk_0228204c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c[];
extern u8 data_ov020_0228104c[];
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void Ov020_SetDuelRecord(int id, int value);

void func_ov020_021d01d0(int phase) {
    UnkPlayer *players;
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;

    if (gOv020_CommandQueue.step == 0) {
        Ov020_StartScreenCommand(4, player, phase, 0);
        players = (UnkPlayer *)data_ov020_0228104c;
        data_ov020_0228204c[0].unk9B8 = phase;
        Ov020_SetDuelRecord(0x1b, players[gOv020_DuelInfo.localPlayer & 1].unk0
                < players[(gOv020_DuelInfo.localPlayer ^ 1) & 1].unk0);
        gOv020_CommandQueue.step++;
        return;
    }
    if (Ov020_IsScreenCommandBusy(4) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
