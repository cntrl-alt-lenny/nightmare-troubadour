typedef unsigned char u8;

typedef struct {
    u8 pad0[0x80c];
    int unk80c;
} UnkCommandQueue;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9B4[0x14];
    int unk9C8;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x300];
    int unk300 : 20;
    int unk300_20 : 4;
    int unk300_24 : 8;
} Unk_0227ff30;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0227ff30 data_ov020_0227ff30;

int func_ov020_021bb1f8(void) {
    int remoteTurn;

    if (gOv020_CommandQueue.unk80c == 0) {
        if (data_ov020_0228204c.unk9C8 != 0
            && data_ov020_0228204c.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
            remoteTurn = 1;
        } else {
            remoteTurn = 0;
        }
        if (remoteTurn + data_ov020_0227ff30.unk300_20 > 0) {
            return 1;
        }
    }
    return 0;
}
