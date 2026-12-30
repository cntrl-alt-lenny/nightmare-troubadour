#include "../game/ov020_card_tables.h"

extern int func_ov020_0224f680(int player, const CardFunctionEntry *rule);

int func_ov020_0224f270(int player) {
    unsigned int i;

    for (i = 0; i < 0x8b; i++) {
        if (func_ov020_0224f680(player, &gOv020_AiMainPhaseOneCards[i])) {
            return 1;
        }
    }
    return 0;
}
