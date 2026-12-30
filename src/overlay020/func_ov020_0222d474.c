typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[4];
    int unk9B8;
    u8 pad9BC[0xa08 - 0x9bc];
    u32 selectedId;
    u32 selectedCopy;
    u8 padA10[8];
    int selectionDone;
    u8 padA1C[8];
    int actionState;
    int selectionPlayer;
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
    int actionSlot;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021daf00(int player, int idx, int flag);
extern void func_ov020_021dffbc(u32 effect, u16 copy, void *previous);
extern void func_ov020_021e0254(u32 effect, u16 copy);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

void func_ov020_0222d474(int activate, int reply, void *previous) {
    switch (data_ov020_0228204c.actionState) {
    case 0:
        data_ov020_0228204c.actionSlot = func_ov020_021daf00(
                data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedIndex, activate);
        data_ov020_0228204c.actionState++;
        return;
    case 1:
        data_ov020_0228204c.actionState++;
        return;
    }
    if (activate != 0) {
        if (reply != 0) {
            func_ov020_021dffbc(((data_ov020_0228204c.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0228204c.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0228204c.selectedId & 0xffff),
                    data_ov020_0228204c.selectedCopy, previous);
        } else {
            func_ov020_021e0254(((data_ov020_0228204c.selectedPlayer << 31) & 0x80000000) |
                                        ((data_ov020_0228204c.actionSlot << 16) & 0x1f0000) |
                                        (data_ov020_0228204c.selectedId & 0xffff),
                    data_ov020_0228204c.selectedCopy);
        }
    } else if (data_ov020_0228204c.unk9B8 == 2) {
        Ov020_QueueSetPlayerFlag(data_ov020_0228204c.unk9B0, 0x13, 1);
    }
    data_ov020_0228204c.selectionDone = 0;
}
