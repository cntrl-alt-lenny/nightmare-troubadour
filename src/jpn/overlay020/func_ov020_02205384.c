#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern u32 Card_GetType(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a95c(int card);

int func_ov020_02205384(int player, int slot, int index) {
    if (player == gOv020_Chain.effect->player && slot == 11) {
        int id = gOv020_Duel.players[player & 1].hand[index].id;

        if (Card_GetType(id) == 2 && Card_IsSpecialSummonOnly(id) == 0 && func_0202a95c(id) != 0) {
            return 0x800;
        }
    }
    return 0;
}
