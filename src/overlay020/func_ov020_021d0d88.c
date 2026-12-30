typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkCommandQueue gOv020_CommandQueue;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021bdc34(int player, int copy);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

void func_ov020_021d0d88(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int handIndex = func_ov020_021bdc34(player, gOv020_CommandQueue.unk2);

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        if (handIndex >= 0) {
            Ov020_StartScreenCommand(0x11, player, handIndex, 0);
            func_ov020_021ca8b8(player, 0xb)->unk14 |= 4;
        }
        gOv020_CommandQueue.unk810++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x11) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
        return;
    }
}
