typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

void func_ov020_021c0aac(int player, int slot) {
    int bit;

    Ov020_GetSlot(player, slot)->unk14 |= 0x100000;
    bit = ((Ov020_GetSlot(player, slot)->unk14 >> 21) & 1) ? 22 : 21;
    Ov020_GetSlot(player, slot)->unk14 |= 1 << bit;
}
