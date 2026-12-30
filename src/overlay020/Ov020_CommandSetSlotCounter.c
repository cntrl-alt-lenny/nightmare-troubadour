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
} UnkCommandQueue;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

void Ov020_CommandSetSlotCounter(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.unk2;
    int value = gOv020_CommandQueue.unk4;
    int add = gOv020_CommandQueue.unk6;
    int slot = (u8)target;

    if (add != 0) {
        Ov020_GetSlot(player, slot)->unk10 += value;
    } else {
        Ov020_GetSlot(player, slot)->unk10 = value;
    }
    gOv020_CommandQueue.unk80c = 0;
}
