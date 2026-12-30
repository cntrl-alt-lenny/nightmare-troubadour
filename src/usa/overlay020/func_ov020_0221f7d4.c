#include "../game/ov020_chain_state.h"

extern int func_ov020_0221f95c(Ov020Effect *effect, int player, int arg2, int slot);

int func_ov020_0221f7d4(int player, int arg1, int slot) {
    return func_ov020_0221f95c(gOv020_Chain.effect, player, arg1, slot) ? 0x800 : 0;
}
