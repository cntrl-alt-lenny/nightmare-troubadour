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
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cb5d8(void) {
    int sourcePlayer = gOv020_CommandQueue.a & 1;
    int sourceSlot = gOv020_CommandQueue.a >> 8;
    int targetPlayer = gOv020_CommandQueue.b & 1;
    int targetSlot = gOv020_CommandQueue.b >> 8;
    int linkKind = gOv020_CommandQueue.c;

    if (gOv020_CommandQueue.step == 0) {
        gOv020_CommandQueue.step++;
        Ov020_StartScreenCommand(0x23, (u16)((u8)sourcePlayer | ((u8)sourceSlot << 8)),
                (u16)((u8)targetPlayer | ((u8)targetSlot << 8)),
                func_ov020_021ca8b8(sourcePlayer, sourceSlot)->unk0);
        return;
    }
    if (Ov020_IsScreenCommandBusy(0x23) != 0) {
        return;
    }
    func_ov020_021bd774(targetPlayer, targetSlot, linkKind, gOv020_CommandQueue.a, 0);
    gOv020_CommandQueue.active = 0;
}
