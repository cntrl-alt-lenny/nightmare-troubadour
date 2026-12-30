typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int Ov020_IsCardProhibited(int cardId, int copy) {
    int player;
    int slot;

    if (copy == 0) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (func_ov020_021ca8b8(player, slot)->id == 0x1368) {
                if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                        (func_ov020_021ca8b8(player, slot)->unkC &
                         ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                    if (Card_HasSameName(cardId, func_ov020_021ca8b8(player, slot)->unk10) != 0) {
                        if (copy < 0) {
                            return 1;
                        }
                        if (Ov020_SlotHasEffectValue(player, slot, 0x1368, copy) == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
