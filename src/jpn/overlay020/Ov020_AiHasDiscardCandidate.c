#include "../game/ov020_duel.h"

typedef int (*Filter)(int player, int slot, int index);
extern int func_ov020_0224d964(int player, Filter filter);
extern int func_ov020_02244934(int player, int level, int cardId);
/* Called as a Filter, so it gets three arguments, though it uses none of them. */
extern int func_ov020_02242378(int player, int slot, int index);

int Ov020_AiHasDiscardCandidate(int player) {
    int index = func_ov020_0224d964(player, func_ov020_02242378);

    if (index < 0) {
        return 0;
    }
    return func_ov020_02244934(player, 1, (u16)gOv020_Duel.players[player & 1].hand[index].id) == 0;
}
