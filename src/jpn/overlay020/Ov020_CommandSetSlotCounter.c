#include "../game/ov020_command.h"
#include "../game/ov020_player.h"

void Ov020_CommandSetSlotCounter(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int target = gOv020_CommandQueue.current.a;
    int value = gOv020_CommandQueue.current.b;
    int add = gOv020_CommandQueue.current.c;
    int slot = (u8)target;

    if (add != 0) {
        Ov020_GetSlot(player, slot)->counter += value;
    } else {
        Ov020_GetSlot(player, slot)->counter = value;
    }
    gOv020_CommandQueue.active = 0;
}
