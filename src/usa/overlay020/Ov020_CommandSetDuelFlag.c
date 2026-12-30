#include "../game/ov020_command.h"
#include "../game/ov020_duel.h"

void Ov020_CommandSetDuelFlag(void) {
    u16 enabled = gOv020_CommandQueue.current.b;
    u16 bit = gOv020_CommandQueue.current.a;

    if (enabled != 0) {
        gOv020_Duel.flags |= 1u << bit;
    } else {
        gOv020_Duel.flags &= ~(1u << bit);
    }
    gOv020_CommandQueue.active = 0;
}
