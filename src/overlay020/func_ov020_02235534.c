typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);

int func_ov020_02235534(int player) {
    u32 card;
    u32 slot = data_ov020_0228204c.unk9E8;

    while (slot <= 4) {
        card = func_ov020_021ca8b8(player, slot)->unk0;

        if (func_ov020_021c4a40(player, slot, 0xfbd) != 0) {
            func_ov020_021ddc08(player, card, slot);
            Ov020_ReturnSlotToHandBySourceCardId(player, slot, 0, 0);
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
        slot = data_ov020_0228204c.unk9E8 + 1;
        data_ov020_0228204c.unk9E8 = slot;
    }
    return 1;
}
