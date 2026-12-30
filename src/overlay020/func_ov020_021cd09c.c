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
    u32 unk4;
    u32 pad8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9ac];
    int unk9AC;
} Unk_0228204c;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);

void func_ov020_021cd09c(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = (u8)gOv020_CommandQueue.a;

    if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
        Unk_021ca8b8 *card = func_ov020_021ca8b8(player, slot);

        card->unk4 = data_ov020_0228204c.unk9AC++;
        func_ov020_021ca198(player, slot, 1, 0);
    }
    gOv020_CommandQueue.active = 0;
}
