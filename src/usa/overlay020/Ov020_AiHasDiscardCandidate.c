#include "../game/ov020_duel.h"

typedef int (*Filter)(int player, int slot, int index);
extern int func_ov020_0224dbec(int player, Filter filter);
extern int func_ov020_02244bbc(int player, int level, int cardId);
/* Called as a Filter, so it gets three arguments, though it uses none of them. */
extern int func_ov020_02242600(int player, int slot, int index);

int Ov020_AiHasDiscardCandidate(int player) {
    int index = func_ov020_0224dbec(player, func_ov020_02242600);

    if (index < 0) {
        return 0;
    }
    return func_ov020_02244bbc(player, 1, (u16)gOv020_Duel.players[player & 1].hand[index].id) == 0;
}
