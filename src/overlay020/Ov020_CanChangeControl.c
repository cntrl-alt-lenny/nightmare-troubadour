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
extern int Card_CannotChangeControl(int x);
extern int Ov020_IsTrapMonster(int player, int slot);
extern int Ov020_FindFreeSpellZone(int player);

int Ov020_CanChangeControl(int player, int slot, int unused) {
    int cardId = Ov020_GetSlot(player, slot)->unk0;

    if (cardId == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        return 1;
    }
    if (~((Ov020_GetSlot(player, slot)->unk14 >> 1) & 1) &
        (Ov020_GetSlot(player, slot)->unkC &
         ~((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1))) {
        if (Card_CannotChangeControl(cardId) != 0) {
            return 0;
        }
    }
    if (Ov020_IsTrapMonster(player, slot) != 0) {
        if (Ov020_FindFreeSpellZone(1 - player) < 0) {
            return 0;
        }
    }
    return 1;
}
