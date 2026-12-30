typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x9c8 - 0x9b4];
    int unk9C8;
    u8 pad9CC[0x9ec - 0x9cc];
    int unk9EC;
    int unk9F0;
} Unk_0228204c;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228104c data_ov020_0228104c;

extern void func_ov020_021bd620(int player, int slot, u16 effect, int all);
extern void func_ov020_021bd300(void);

void func_ov020_021cacc8(void) {
    u16 removeEffect = gOv020_CommandQueue.a;

    if (data_ov020_0228204c.unk9C8 == 0
        || data_ov020_0228204c.unk9B0 == gOv020_DuelInfo.localPlayer) {
        if (removeEffect != 0) {
            func_ov020_021bd620(data_ov020_0228204c.unk9B0, 11, 0x11ed, 1);
        }
        data_ov020_0228204c.unk9EC = 12;
        data_ov020_0228204c.unk9F0 = 0;
    }
    data_ov020_0228104c.unkF98 &= ~2;
    data_ov020_0228104c.unkF98 &= ~1;
    func_ov020_021bd300();
    gOv020_CommandQueue.active = 0;
}
