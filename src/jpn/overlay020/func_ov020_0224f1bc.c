#include "../game/ov020_card_tables.h"

typedef struct Ov020Effect Ov020Effect;
extern int Card_IsMonster(int id);
extern int func_ov020_0224808c(int player, const CardFunctionEntry *entry, Ov020Effect *previous);

int func_ov020_0224f1bc(int player) {
    unsigned int i;

    for (i = 0; i < 0x61; i++) {
        if (Card_IsMonster(gOv020_AiCardRules[i].card)) {
            if (func_ov020_0224808c(player, &gOv020_AiCardRules[i], 0)) {
                return 1;
            }
        }
    }
    return 0;
}
