#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_0222b08c(int activate, int reply, void *previous);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_021ddd28(u32 trigger, int copy, Ov020Effect *previous);
extern void func_ov020_021ddfc0(u32 trigger, int copy);

void Ov020_ActivateSelectedHandMonster(void *previous) {
    if (data_ov020_0227f9cc.selectedId == 0xfee) {
        func_ov020_0222b08c(1, 0, 0);
        return;
    }
    gOv020_Chain.suppressEvents = 1;
    Ov020_PayChainEnergyCost(data_ov020_0227f9cc.selectedPlayer);
    if (previous != 0) {
        func_ov020_021ddd28((((u32)data_ov020_0227f9cc.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                        (data_ov020_0227f9cc.selectedId & 0xffff),
                (u16)data_ov020_0227f9cc.selectedCopy, previous);
    } else {
        func_ov020_021ddfc0((((u32)data_ov020_0227f9cc.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                        (data_ov020_0227f9cc.selectedId & 0xffff),
                (u16)data_ov020_0227f9cc.selectedCopy);
    }
    data_ov020_0227f9cc.selectionDone = 0;
}
