#include "../game/ov020_chain_state.h"

extern void func_ov020_021d38a0(int player, int slot, u16 id, int opposing);
extern void func_ov020_021d23b4(int player, u32 mask);

int Ov020_ResolveSetSelfAndShuffleMonsters(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        func_ov020_021d38a0(effect->player, effect->slot, effect->id, 0);
        return 0x7f;
    case 0x7f:
        func_ov020_021d23b4(effect->player, 0x1f);
        return 0;
    }
    return 0;
}
