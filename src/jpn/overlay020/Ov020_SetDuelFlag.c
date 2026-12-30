#include "../game/ov020_duel.h"

void Ov020_SetDuelFlag(int bit, int set) {
    if (set != 0) {
        gOv020_Duel.flags |= (1 << bit);
    } else {
        gOv020_Duel.flags &= ~(1 << bit);
    }
}
