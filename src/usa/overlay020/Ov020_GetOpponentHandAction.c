#include "../game/ov020_chain_state.h"
#include "../game/ov020_selection.h"

/* A selection filter: any card in the other player's hand may be picked. */
int Ov020_GetOpponentHandAction(int player, int area, int unusedIndex) {
    if (player != gOv020_Chain.effect->player) {
        if (area == 0xb) {
            return 0x800;
        }
    }
    return 0;
}
