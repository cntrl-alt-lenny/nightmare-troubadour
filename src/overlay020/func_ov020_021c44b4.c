typedef unsigned int u32;

extern u32 Card_GetType(int id);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern int func_ov020_021c477c(int player, int cardId, int exceptSlot);

int func_ov020_021c44b4(int cardId, int player, int slot) {
    if (Card_GetType(cardId) == 0x16) {
        int count = 0;

        if (Ov020_IsUnaffectedBySpell(player, slot, 0) != 0) {
            return count;
        }
        count += func_ov020_021c477c(player, cardId, -1);
        if (Ov020_IsUnaffectedBySpell(player, slot, 1) != 0) {
            return count;
        }
        count += func_ov020_021c477c(1 - player, cardId, -1);
        return count;
    }
    return func_ov020_021c477c(0, cardId, -1) + func_ov020_021c477c(1, cardId, -1);
}
