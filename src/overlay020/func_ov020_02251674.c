#include "game/ov020_card_tables.h"

extern int func_ov020_02251a84(int player, const CardFunctionEntry *rule);

int func_ov020_02251674(int player) {
    unsigned int i;

    for (i = 0; i < 0x8b; i++) {
        if (func_ov020_02251a84(player, &gOv020_AiMainPhaseOneCards[i])) {
            return 1;
        }
    }
    return 0;
}
