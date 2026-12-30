#include "../game/ov020_effect.h"
#include "../game/ov020_card_tables.h"

extern int func_ov020_02248314(int player, const CardFunctionEntry *entry, Ov020Effect *previous);
extern int func_ov020_0224f444(int player);

int func_ov020_022482a4(int player) {
    unsigned int i;
    const CardFunctionEntry *entry = gOv020_AiEventReplyCards;

    for (i = 0; i < 130; i++, entry++) {
        if (func_ov020_02248314(player, entry, 0)) {
            return 1;
        }
    }
    if (func_ov020_0224f444(player)) {
        return 1;
    }
    return 0;
}
