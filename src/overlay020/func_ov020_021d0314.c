typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x24];
    int unk24;
    int unk28;
    int pad2c;
    int unk30;
    int unk34;
    u8 pad38[0x794];
} UnkPlayer;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020DuelInfo gOv020_DuelInfo;
extern UnkPlayer data_ov020_0228104c[];
extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021d0314(void) {
    int sender = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int winner = gOv020_CommandQueue.unk2;

    if (gOv020_CommandQueue.unk810 == 0) {
        if (sender == (gOv020_DuelInfo.unk4 ^ 1)) {
            int flags[2];
            int i;

            switch (winner) {
            case 1:
                winner = 2;
                break;
            case 2:
                winner = 1;
                break;
            }
            flags[0] = gOv020_CommandQueue.unk4;
            flags[1] = gOv020_CommandQueue.unk6;
            for (i = 0; i < 2; i++) {
                int value = flags[i];

                data_ov020_0228104c[i & 1].unk24 = value & 1;
                data_ov020_0228104c[i & 1].unk28 = (value >> 1) & 1;
                data_ov020_0228104c[i & 1].unk30 = (value >> 2) & 1;
                data_ov020_0228104c[i & 1].unk34 = (value >> 3) & 1;
            }
        }
        Ov020_StartScreenCommand(2, winner, 0, 0);
        gOv020_CommandQueue.unk810++;
        return;
    }
    if (Ov020_IsScreenCommandBusy(2) == 0) {
        gOv020_CommandQueue.unk80c = 0;
    }
}
