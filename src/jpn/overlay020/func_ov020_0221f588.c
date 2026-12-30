#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_shared.h"

extern int func_ov020_0221f3bc(Ov020Effect *effect, int idx);

int func_ov020_0221f588(int player, int loc, int idx) {
    int i;

    if (player == gOv020_Chain.effect->player && loc == 11) {
        for (i = 0; data_ov020_0227ba24[i].unk0_0 != 0; i++) {
            if (data_ov020_0227ba24[i].unk0_0 == gOv020_Duel.players[player & 1].hand[idx].id &&
                func_ov020_0221f3bc(gOv020_Chain.effect, i) != 0) {
                return 0x800;
            }
        }
    }
    return 0;
}
