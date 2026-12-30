typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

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
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
    int unk24;
} Ov020Battle;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bcfa0(int player, int slot, int sourceId);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cb088(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    int targetSlot = gOv020_CommandQueue.b;
    int targetPlayer = gOv020_CommandQueue.c;

    if (gOv020_CommandQueue.step == 0) {
        gOv020_Battle.direct = 0;
        gOv020_Battle.player = player;
        gOv020_Battle.other = targetPlayer;
        gOv020_Battle.slot = slot;
        gOv020_Battle.otherSlot = targetSlot;
        gOv020_Battle.unk24 = 0;
        if (func_ov020_021ca8b8(targetPlayer, targetSlot)->unkC == 0 &&
                func_ov020_021ca8b8(targetPlayer, targetSlot)->unk8 != 0) {
            if (func_ov020_021bcfa0(player, slot, 0x1846) != 0) {
                func_ov020_021bd774(player, 0xb, 4, 0x1846, 0);
            }
        }
        Ov020_StartScreenCommand(0xb, slot, targetPlayer, targetSlot);
        gOv020_CommandQueue.step++;
    }
    if (Ov020_IsScreenCommandBusy(0xb) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
