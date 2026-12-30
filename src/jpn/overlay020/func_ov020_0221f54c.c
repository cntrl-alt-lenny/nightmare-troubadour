#include "../game/ov020_chain_state.h"

extern int func_ov020_0221f6d4(Ov020Effect *effect, int player, int arg2, int slot);

int func_ov020_0221f54c(int player, int arg1, int slot) {
    return func_ov020_0221f6d4(gOv020_Chain.effect, player, arg1, slot) ? 0x800 : 0;
}
