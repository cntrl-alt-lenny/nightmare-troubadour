typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    int pad0[0x272];
    int unk9c8;
} Unk_0228204c;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;

int func_ov020_021e0760(Ov020Effect *effect) {
    if (data_ov020_0228204c.unk9c8 == 0) {
        return 0;
    }
    return gOv020_DuelInfo.localPlayer != (effect->player ^ effect->swapPlayer);
}
