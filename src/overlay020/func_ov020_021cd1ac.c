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
extern void func_ov020_021bd0fc(int player, int slot, int index, int kind, int value);

void func_ov020_021cd1ac(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.unk2;

    func_ov020_021bd0fc(player, (u8)target, (u8)(target >> 8),
            gOv020_CommandQueue.unk4, gOv020_CommandQueue.unk6);
    gOv020_CommandQueue.unk80c = 0;
}
