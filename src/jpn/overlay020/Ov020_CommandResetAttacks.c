#include "../game/ov020_command.h"
#include "../game/ov020_player.h"

void Ov020_CommandResetAttacks(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int i;

    for (i = 0; i < 5; i++) {
        Ov020_GetSlot(player, i)->flags &= ~0x200000;
        Ov020_GetSlot(player, i)->flags &= ~0x400000;
    }
    gOv020_CommandQueue.active = 0;
}
