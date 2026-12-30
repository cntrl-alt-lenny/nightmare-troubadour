#include "../game/ov020_card_tables.h"
#include "../game/ov020_effect.h"

extern int func_ov020_0224808c(int player, const CardFunctionEntry *entry, Ov020Effect *previous);
extern int Card_IsMonster(int id);

int func_ov020_02247f30(int player, Ov020Effect *link) {
    unsigned int i;
    const CardFunctionEntry *entry;

    entry = gOv020_AiChainReplyRules;
    for (i = 0; i < 44; i++, entry++) {
        if (func_ov020_0224808c(player, entry, link)) {
            return 1;
        }
    }
    if (player == (link->player ^ link->swapPlayer) && !Card_IsMonster(link->id) && link->id != 0x13f9) {
        return 0;
    }
    entry = gOv020_AiEventReplyCards;
    for (i = 0; i < 130; i++, entry++) {
        if (func_ov020_0224808c(player, entry, link)) {
            return 1;
        }
    }
    return 0;
}
