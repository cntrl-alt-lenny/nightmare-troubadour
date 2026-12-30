typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

int func_ov020_021c41c8(int player, int cardId, int minimum) {
    int slot;
    int count = 0;

    for (slot = 5; slot <= 10; slot++) {
        int id = Ov020_GetSlot(player, slot)->unk0;

        if (id > 0 && id == cardId) {
            if (~((Ov020_GetSlot(player, slot)->unk14 >> 1) & 1) &
                (Ov020_GetSlot(player, slot)->unkC &
                 ~((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1))) {
                if (Ov020_GetSlot(player, slot)->unk10 >= minimum) {
                    count++;
                }
            }
        }
    }
    return count;
}
