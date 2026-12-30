#include "../game/ov020_card_tables.h"

extern int func_ov020_0224f680(int player, const CardFunctionEntry *rule);

int func_ov020_0224f224(int player) {
    unsigned int i;
    const CardFunctionEntry *rule;

    for (i = 0, rule = gOv020_AiBattleCards; i < 4; i++, rule++) {
        if (func_ov020_0224f680(player, rule) != 0) {
            return 1;
        }
    }
    return 0;
}
