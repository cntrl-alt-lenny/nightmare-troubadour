typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern void func_ov020_021bd6a4(int player, int slot, u16 effect, int all);
extern void func_ov020_021bd620(int player, int slot, u16 effect, int all);

void Ov020_CommandRemoveSlotEffect(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.unk2;
    int slot = (u8)(target & 0xf);
    int kind = target >> 4;
    int effect = gOv020_CommandQueue.unk4;
    int all = gOv020_CommandQueue.unk6;

    if (kind >= 6) {
        func_ov020_021bd6a4(player, slot, effect, all);
    } else {
        func_ov020_021bd620(player, slot, effect, all);
    }
    gOv020_CommandQueue.unk80c = 0;
}
