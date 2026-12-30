#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021d3d54(int player, int slot);
extern void func_ov020_021ddef0(u32 trigger, int copy, Ov020Effect *previous);
extern void func_ov020_021de188(u32 trigger, int copy);

void func_ov020_0222b55c(void *previous) {
    int player = data_ov020_0227fc6c.selectedPlayer;
    int slot = data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex;
    u32 category = 3;

    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        category = 0;
        func_ov020_021d3d54(player, slot);
    }
    if (previous != 0) {
        func_ov020_021ddef0((((unsigned int)player << 31) & 0x80000000) | ((category << 21) & 0xe00000) |
                                    ((slot << 16) & 0x1f0000) |
                                    (data_ov020_0227fc6c.selectedId & 0xffff),
                (u16)data_ov020_0227fc6c.selectedCopy, previous);
    } else {
        func_ov020_021de188((((unsigned int)player << 31) & 0x80000000) |
                                    (((player != data_ov020_0227fc6c.selectionPlayer) << 24) & 0x1000000) |
                                    ((category << 21) & 0xe00000) | ((slot << 16) & 0x1f0000) |
                                    (data_ov020_0227fc6c.selectedId & 0xffff),
                (u16)data_ov020_0227fc6c.selectedCopy);
    }
    data_ov020_0227fc6c.selectionDone = 0;
}
