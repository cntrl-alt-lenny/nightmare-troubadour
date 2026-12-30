typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int unk9B4;
    int unk9B8;
    u8 pad9BC[0xa18 - 0x9bc];
    int unkA18;
    int actionRunning;
    int unkA20;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_DispatchSelectedAction(void);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int func_ov020_021baf0c(void) {
    if (data_ov020_0228204c.actionRunning == 0) {
        return 0;
    }
    Ov020_DispatchSelectedAction();
    if (data_ov020_0228204c.unkA18 == 0) {
        data_ov020_0228204c.actionRunning = 0;
    }
    if (data_ov020_0228204c.unkA18 == 0 && data_ov020_0228204c.unk9B8 == 2) {
        switch (data_ov020_0228204c.unkA20) {
        case 3:
        case 8:
        case 9:
            Ov020_QueueSetPlayerFlag(data_ov020_0228204c.turnPlayer, 0x13, 1);
            break;
        }
    }
    return 1;
}
