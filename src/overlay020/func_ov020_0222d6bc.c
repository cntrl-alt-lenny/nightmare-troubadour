typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xa08];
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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d5e10(int player, int slot);
extern void func_ov020_021dffbc(u32 effect, u16 copy, void *previous);
extern void func_ov020_021e0254(u32 effect, u16 copy);

void func_ov020_0222d6bc(void *previous) {
    int player = data_ov020_0228204c.selectedPlayer;
    int slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
    u32 category = 3;

    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        category = 0;
        func_ov020_021d5e10(player, slot);
    }
    if (previous != 0) {
        func_ov020_021dffbc((((unsigned int)player << 31) & 0x80000000) | ((category << 21) & 0xe00000) |
                                    ((slot << 16) & 0x1f0000) |
                                    (data_ov020_0228204c.selectedId & 0xffff),
                data_ov020_0228204c.selectedCopy, previous);
    } else {
        func_ov020_021e0254((((unsigned int)player << 31) & 0x80000000) |
                                    (((player != data_ov020_0228204c.selectionPlayer) << 24) & 0x1000000) |
                                    ((category << 21) & 0xe00000) | ((slot << 16) & 0x1f0000) |
                                    (data_ov020_0228204c.selectedId & 0xffff),
                data_ov020_0228204c.selectedCopy);
    }
    data_ov020_0228204c.selectionDone = 0;
}
