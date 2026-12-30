#include "../game/ov020_command.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021c7f98(int player, int slot, int bit, int enabled);

void Ov020_CommandClearPendingActivation(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = (u8)gOv020_CommandQueue.current.a;

    if (Ov020_GetSlot(player, slot)->card.id != 0) {
        Ov020Slot *card = Ov020_GetSlot(player, slot);

        card->serial = data_ov020_0227f9cc.serial++;
        func_ov020_021c7f98(player, slot, 1, 0);
    }
    gOv020_CommandQueue.active = 0;
}
