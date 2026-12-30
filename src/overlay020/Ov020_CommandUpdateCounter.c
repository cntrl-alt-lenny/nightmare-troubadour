#include "game/ov020_command.h"
#include "game/ov020_player.h"

extern int func_0202a7f8(int id);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandUpdateCounter(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slotOrId = gOv020_CommandQueue.current.a;
    int increment = gOv020_CommandQueue.current.b;
    int amount = gOv020_CommandQueue.current.c;

    if (amount > 0) {
        if (gOv020_CommandQueue.step == 0) {
            Ov020_StartScreenCommand(0x24, (u16)((u8)player | 0x1000), amount, slotOrId);
            gOv020_CommandQueue.step++;
            return;
        }
        if (Ov020_IsScreenCommandBusy(0x24) != 0) {
            return;
        }
    } else {
        int cardId = Ov020_GetSlot(player, slotOrId)->card.id;

        if (cardId != 0 && func_0202a7f8(cardId) != 0) {
            if (increment != 0) {
                if (gOv020_CommandQueue.step == 0) {
                    Ov020_GetSlot(player, slotOrId)->counter++;
                    Ov020_StartScreenCommand(0x24, (u16)((u8)player | ((u8)slotOrId << 8)),
                            Ov020_GetSlot(player, slotOrId)->counter, cardId);
                    gOv020_CommandQueue.step++;
                    return;
                }
                if (Ov020_IsScreenCommandBusy(0x24) != 0) {
                    return;
                }
            } else {
                Ov020_GetSlot(player, slotOrId)->counter = 0;
            }
        }
    }
    gOv020_CommandQueue.active = 0;
}
