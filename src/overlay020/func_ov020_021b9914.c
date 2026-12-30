typedef unsigned char u8;

typedef struct {
    u8 pad0[8];
    int playerType[2];
    u8 pad10[0x1d4];
    int unk1e4;
    int unk1e8;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9c8];
    int unk9c8;
} Unk_0228204c;

extern u8 data_ov020_0228104c[0x1a7c];
extern u8 gOv020_CardList[0x310];
extern u8 gOv020_CommandQueue[0x81c];
extern u8 data_ov020_0227f840[0x18];
extern u8 data_ov020_02280274[0x5bc];
extern u8 gOv020_Battle[0x114];
extern u8 data_ov020_0227f8b8[0x68];
extern u8 data_ov020_0227f858[0x60];
extern u8 data_ov020_0227ff30[0x344];
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_021bbe28(void *dst, int size);

void func_ov020_021b9914(void) {
    func_ov020_021bbe28(data_ov020_0228104c, sizeof(data_ov020_0228104c));
    func_ov020_021bbe28(gOv020_CardList, sizeof(gOv020_CardList));
    func_ov020_021bbe28(gOv020_CommandQueue, sizeof(gOv020_CommandQueue));
    func_ov020_021bbe28(data_ov020_0227f840, sizeof(data_ov020_0227f840));
    func_ov020_021bbe28(data_ov020_02280274, sizeof(data_ov020_02280274));
    func_ov020_021bbe28(gOv020_Battle, sizeof(gOv020_Battle));
    func_ov020_021bbe28(data_ov020_0227f8b8, sizeof(data_ov020_0227f8b8));
    func_ov020_021bbe28(data_ov020_0227f858, sizeof(data_ov020_0227f858));
    func_ov020_021bbe28(data_ov020_0227ff30, sizeof(data_ov020_0227ff30));
    if (gOv020_DuelInfo.playerType[0] == 2 || gOv020_DuelInfo.playerType[1] == 2) {
        data_ov020_0228204c.unk9c8 = 1;
    }
    gOv020_DuelInfo.unk1e4 = 0;
    gOv020_DuelInfo.unk1e8 = 0;
}
