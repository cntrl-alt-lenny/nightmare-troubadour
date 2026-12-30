#include "../game/ov020_command.h"
#include "../game/ov020_player.h"

void Ov020_CommandSetPlayerFlag(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    u16 enabled = gOv020_CommandQueue.current.b;
    u16 bit = gOv020_CommandQueue.current.a;

    if (enabled != 0) {
        Ov020_GetSlot(player, 11)->flags |= 1u << bit;
    } else {
        Ov020_GetSlot(player, 11)->flags &= ~(1u << bit);
    }
    gOv020_CommandQueue.active = 0;
}
