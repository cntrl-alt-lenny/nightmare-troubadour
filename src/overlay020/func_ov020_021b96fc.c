typedef unsigned char u8;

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
    u8 pad9B8[0xc];
    int unk9C4;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;

extern void func_ov020_021b9914(void);
extern void func_ov020_021b8a44(char *script);

int func_ov020_021b96fc(char *script) {
    func_ov020_021b9914();
    data_ov020_0228204c.unk9C4 = 1;
    gOv020_DuelInfo.randomSeed = 0;
    gOv020_DuelInfo.localPlayer = 0;
    gOv020_DuelInfo.playerType[0] = 0;
    gOv020_DuelInfo.playerType[1] = 1;
    gOv020_DuelInfo.startingPlayer = 0;
    data_ov020_0228204c.unk9B4 = 9;
    data_ov020_0228204c.unk9A8 = 0;
    data_ov020_0228204c.turnPlayer = 0;
    func_ov020_021b8a44(script);
    return 1;
}
