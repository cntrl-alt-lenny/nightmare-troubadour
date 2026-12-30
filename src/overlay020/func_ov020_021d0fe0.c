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
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern UnkCommandQueue gOv020_CommandQueue;

extern int func_ov020_021bda38(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bd620(int player, int slot, int effectId, int removeAll);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021d0fe0(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    int previous = func_ov020_021bda38(player, slot);
    int count = (previous == 0 || previous > gOv020_CommandQueue.b) ? gOv020_CommandQueue.b : previous;

    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        gOv020_CommandQueue.active = 0;
        return;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        func_ov020_021bd620(player, slot, 0x1130, 1);
        func_ov020_021bd774(player, slot, 3, 0x1130, count);
        Ov020_StartScreenCommand(0x26, player, slot, count);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x26) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
