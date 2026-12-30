typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern u32 Card_GetIcon(int id);
extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c3eac(int player);
extern int Ov020_FindFreeSpellZone(int player);

int func_ov020_021c3160(int player, int cardId) {
    if (Card_GetIcon(cardId) == 2) {
        if (Ov020_CountActiveCards(0x16df) != 0 &&
                func_ov020_021ca8b8(player, 10)->unk0 == 0 &&
                func_ov020_021c3eac(player) >= 5) {
            return 0;
        }
        return 1;
    }
    return Ov020_FindFreeSpellZone(player) >= 0;
}
