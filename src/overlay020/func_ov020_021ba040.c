typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9c0];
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

typedef int (*DuelStep)(void);

extern Unk_0228204c data_ov020_0228204c;
extern DuelStep data_ov020_0227de14[];
extern Ov020DuelInfo gOv020_DuelInfo;

extern int func_ov020_021bb27c(void);
extern int func_ov020_021d2cac(void);

int func_ov020_021ba040(void) {
    if (data_ov020_0227de14[data_ov020_0228204c.duelStep] != 0) {
        if (data_ov020_0228204c.linked != 0) {
            if (func_ov020_021bb27c() == 0) {
                return 1;
            }
        }
        if (func_ov020_021d2cac() == 0) {
            if (data_ov020_0227de14[data_ov020_0228204c.duelStep]() != 0) {
                data_ov020_0228204c.duelStep++;
                data_ov020_0228204c.stepState = 0;
            }
        }
        return 0;
    }
    gOv020_DuelInfo.winner = data_ov020_0228204c.winner;
    return 1;
}
