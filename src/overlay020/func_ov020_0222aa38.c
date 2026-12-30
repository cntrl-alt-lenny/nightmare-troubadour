typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueShowActiveCardEffects(int player, int cardId);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect, unsigned short sourceCardId);

int func_ov020_0222aa38(void) {
    int scan, markedSlots, slot, player, opposing;

    if (Ov020_CountActiveCards(0x12fb) != 0) {
        markedSlots = 0;
        for (scan = 0; scan < 2; scan++) {
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_SlotHasEffect(scan, slot, 0x12ea) != 0) {
                    markedSlots |= 1 << (slot + scan * 16);
                }
            }
        }
        if (markedSlots != 0) {
            Ov020_QueueShowActiveCardEffects(-1, 0x12fb);
            for (scan = 0; scan < 2; scan++) {
                player = data_ov020_0228204c.unk9b0 ^ scan;
                opposing = func_ov020_021c45c8(1 - player, 0x12fb) > 0;
                for (slot = 0; slot < 5; slot++) {
                    if (markedSlots & (1 << (player * 16 + slot))) {
                        Ov020_SendSlotToGraveBySourceCardId(player, slot, opposing, 0x12fb);
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
