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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect, unsigned short sourceCardId);

int func_ov020_02235244(int turnPlayer) {
    int side;

    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int slot;

        for (slot = 0; slot <= 4; slot++) {
            int id = Ov020_GetSlot(player, slot)->unk0;

            if ((Ov020_GetSlot(player, slot)->unk14 >> 3) & 1) {
                if (~((Ov020_GetSlot(player, slot)->unk14 >> 1) & 1) &
                    (Ov020_GetSlot(player, slot)->unkC &
                     ~((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1))) {
                    if (id != 0x1386 && id != 0x1387 && id != 0x1388) {
                        continue;
                    }
                    func_ov020_021ddc08(player, id, slot);
                    Ov020_SendSlotToGraveBySourceCardId(player, slot, 0, 0);
                    return 0;
                }
            }
        }
    }
    return 1;
}
