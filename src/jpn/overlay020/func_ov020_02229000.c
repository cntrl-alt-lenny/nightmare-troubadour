#include "../game/ov020_duel.h"

extern int Ov020_CountActiveMonstersIncludingBattle(int cardId);
extern int func_ov020_021c2944(int cardId);
extern void func_ov020_021d17cc(int cardId);

int func_ov020_02229000(void) {
    int fieldSpell = 0;
    int player;

    for (player = 0; player < 2; player++) {
        if (Ov020_GetSlot(player, 10)->card.id != 0 && Ov020_GetSlot(player, 10)->faceUp != 0 &&
            ((Ov020_GetSlot(player, 10)->flags >> 1) & 1) == 0 &&
            (gOv020_Duel.leavingSlots & (1 << (player * 16 + 10))) == 0) {
            fieldSpell = Ov020_GetSlot(player, 10)->card.id;
        }
    }
    if (fieldSpell == 0) {
        if (Ov020_CountActiveMonstersIncludingBattle(0x13a2) != 0) {
            fieldSpell = 0x10f4;
        }
    }
    if (gOv020_Duel.fieldSpell == func_ov020_021c2944(fieldSpell)) {
        return 0;
    }
    func_ov020_021d17cc(fieldSpell);
    return 1;
}
