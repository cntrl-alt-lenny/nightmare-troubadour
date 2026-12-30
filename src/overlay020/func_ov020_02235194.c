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
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);

int func_ov020_02235194(int player) {
    u32 slot = data_ov020_0228204c.unk9E8;

    while (slot <= 4) {
        func_ov020_021ca8b8(player, slot);
        if (Ov020_SlotHasEffect(player, slot, 0x1619) != 0) {
            Ov020_QueueShowCardEffect(player, 0x1619);
            Ov020_ReturnSlotToHandBySourceCardId(player, slot, 0, 0x1619);
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
        slot = data_ov020_0228204c.unk9E8 + 1;
        data_ov020_0228204c.unk9E8 = slot;
    }
    return 1;
}
