#include "../game/ov020_player.h"

extern int Card_IsToken(int id);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern void func_ov020_021d3c64(int player, int slot, int c, int id, int opposing);
/* The callee ignores the fifth argument, but it is passed on the stack here. */
extern void func_ov020_021d3b6c(int a, int b, int c, int d, int unused);

void func_ov020_021d36d8(int player, int slot, u16 id, int opposing) {
    int canFaceDown = Card_IsToken(Ov020_GetSlot(player, slot)->card.id) == 0;

    if (Ov020_CountActiveCards(0x135d) != 0) {
        return;
    }
    if (Card_GetType(id) == 0x16 && Ov020_IsUnaffectedBySpell(player, slot, opposing) != 0) {
        return;
    }
    if (canFaceDown && Ov020_GetSlot(player, slot)->faceUp != 0) {
        if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
            func_ov020_021d3c64(player, slot, 0, id, opposing);
        } else {
            func_ov020_021d3b6c(player, slot, 1, 0, id);
        }
    } else {
        if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
            func_ov020_021d3b6c(player, slot, 0, 0, id);
        }
    }
}
