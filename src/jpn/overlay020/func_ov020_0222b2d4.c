#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021d3b8c(int player, int slot);
extern void func_ov020_021ddd28(u32 trigger, int copy, Ov020Effect *previous);
extern void func_ov020_021ddfc0(u32 trigger, int copy);

void func_ov020_0222b2d4(void *previous) {
    int player = data_ov020_0227f9cc.selectedPlayer;
    int slot = data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex;
    u32 category = 3;

    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        category = 0;
        func_ov020_021d3b8c(player, slot);
    }
    if (previous != 0) {
        func_ov020_021ddd28((((unsigned int)player << 31) & 0x80000000) | ((category << 21) & 0xe00000) |
                                    ((slot << 16) & 0x1f0000) |
                                    (data_ov020_0227f9cc.selectedId & 0xffff),
                (u16)data_ov020_0227f9cc.selectedCopy, previous);
    } else {
        func_ov020_021ddfc0((((unsigned int)player << 31) & 0x80000000) |
                                    (((player != data_ov020_0227f9cc.selectionPlayer) << 24) & 0x1000000) |
                                    ((category << 21) & 0xe00000) | ((slot << 16) & 0x1f0000) |
                                    (data_ov020_0227f9cc.selectedId & 0xffff),
                (u16)data_ov020_0227f9cc.selectedCopy);
    }
    data_ov020_0227f9cc.selectionDone = 0;
}
