#include "../game/ov020_duel.h"

extern int func_ov020_021c2944(int cardId);

int func_ov020_021c0b98(int cardId) {
    if (cardId == 0x10f4 && gOv020_Duel.fieldSpell == func_ov020_021c2944(0x150b)) {
        return 1;
    }
    return gOv020_Duel.fieldSpell == func_ov020_021c2944(cardId);
}
