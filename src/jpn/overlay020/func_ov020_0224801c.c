#include "../game/ov020_effect.h"
#include "../game/ov020_card_tables.h"

extern int func_ov020_0224808c(int player, const CardFunctionEntry *entry, Ov020Effect *previous);
extern int func_ov020_0224f1bc(int player);

int func_ov020_0224801c(int player) {
    unsigned int i;
    const CardFunctionEntry *entry = gOv020_AiEventReplyCards;

    for (i = 0; i < 130; i++, entry++) {
        if (func_ov020_0224808c(player, entry, 0)) {
            return 1;
        }
    }
    if (func_ov020_0224f1bc(player)) {
        return 1;
    }
    return 0;
}
