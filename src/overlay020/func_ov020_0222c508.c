typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    char pad0[0xa10];
    int unkA10;
    int padA14;
    int unkA18;
    int unkA1C;
    int unkA20;
    int padA24;
    int unkA28;
    int padA2C[5];
    int unkA40;
} Unk_0228204c;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

void func_ov020_0222c508(int value) {
    data_ov020_0228204c.unkA10 = 10;
    data_ov020_0228204c.unkA40 = value;
    data_ov020_0228204c.unkA1C = 0;
    data_ov020_0228204c.unkA18 = 0;
    data_ov020_0228204c.unkA28 = gOv020_DuelInfo.localPlayer;
}
