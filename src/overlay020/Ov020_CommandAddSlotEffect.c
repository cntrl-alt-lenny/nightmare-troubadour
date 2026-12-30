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
extern void func_ov020_021bd774(int player, int slot, int kind, int effect, int value);

void Ov020_CommandAddSlotEffect(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.unk2;
    int effect = gOv020_CommandQueue.unk4;
    int value = gOv020_CommandQueue.unk6;
    int slot = (u8)(target & 0xf);
    int kind = target >> 4;

    func_ov020_021bd774(player, slot, kind, effect, value);
    gOv020_CommandQueue.unk80c = 0;
}
