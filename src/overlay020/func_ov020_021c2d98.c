#include "game/ov020_duel.h"

extern int func_ov020_021c4b44(int cardId);

int func_ov020_021c2d98(int cardId) {
    if (cardId == 0x10f4 && gOv020_Duel.fieldSpell == func_ov020_021c4b44(0x150b)) {
        return 1;
    }
    return gOv020_Duel.fieldSpell == func_ov020_021c4b44(cardId);
}
