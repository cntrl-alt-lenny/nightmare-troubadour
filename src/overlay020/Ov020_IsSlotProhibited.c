typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern int Card_HasSameName(int first, int second);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int Ov020_IsSlotProhibited(int player, int slot) {
    int i;
    int j;
    int id = Ov020_GetSlot(player, slot)->unk0;

    if (id == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (Ov020_IsUnaffectedBySpell(player, slot, player != i) == 0) {
            for (j = 5; j < 10; j++) {
                if (Ov020_GetSlot(i, j)->unk0 == 0x1368 &&
                        (~((Ov020_GetSlot(i, j)->unk14 >> 1) & 1) &
                         (Ov020_GetSlot(i, j)->unkC &
                          ~((Ov020_GetSlot(i, j)->unk14 >> 5) & 1))) != 0 &&
                        Card_HasSameName(id, Ov020_GetSlot(i, j)->unk10) != 0) {
                    int value = Ov020_GetSlot(player, slot)->unk0_13 +
                            Ov020_GetSlot(player, slot)->unk0_22 * 2;
                    if (Ov020_SlotHasEffectValue(i, j, 0x1368, value) == 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
