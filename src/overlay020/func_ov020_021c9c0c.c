typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x808];
    int unk808;
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9B4[0x9d0 - 0x9b4];
    int unk9D0;
    u8 pad9D4[0x9dc - 0x9d4];
    int unk9DC;
    u8 pad9E0[0xa10 - 0x9e0];
    int unkA10;
} Unk_0228204c;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 5;
    u32 unk300_5 : 1;
    u32 unk300_6 : 26;
} Unk_0227ff30;

extern UnkCommandQueue gOv020_CommandQueue;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0227ff30 data_ov020_0227ff30;

extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021bb1f8(void);

int func_ov020_021c9c0c(int player) {
    if (gOv020_CommandQueue.unk80c != 0 || gOv020_CommandQueue.unk808 != 0) {
        return 0;
    }
    if (gOv020_PlayerTypes[player] == 1) {
        if (data_ov020_0228204c.turnPlayer == player && data_ov020_0228204c.unk9D0 != 0 &&
                data_ov020_0228204c.unk9DC == 3) {
            return 1;
        }
        return 0;
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        if (data_ov020_0228204c.unkA10 != 0 || Ov020_IsScreenCommandBusy(0x31) != 0) {
            return 1;
        }
        return 0;
    }
    if (data_ov020_0227ff30.unk300_5 == 0) {
        if (func_ov020_021bb1f8() != 0) {
            return 1;
        }
    }
    return 0;
}
