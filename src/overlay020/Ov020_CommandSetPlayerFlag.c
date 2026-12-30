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
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

void Ov020_CommandSetPlayerFlag(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    u16 enabled = gOv020_CommandQueue.b;
    u16 bit = gOv020_CommandQueue.a;

    if (enabled != 0) {
        Ov020_GetSlot(player, 11)->unk14 |= 1u << bit;
    } else {
        Ov020_GetSlot(player, 11)->unk14 &= ~(1u << bit);
    }
    gOv020_CommandQueue.active = 0;
}
