#include "game/ov020_battle.h"
#include "game/ov020_command.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandAttackDirectly(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;

    if (gOv020_CommandQueue.step == 0) {
        gOv020_Battle.direct = 1;
        gOv020_Battle.player = player;
        gOv020_Battle.other = 1 - player;
        gOv020_Battle.slot = slot;
        gOv020_Battle.otherSlot = 5;
        Ov020_StartScreenCommand(11, slot, 1 - player, 5);
        gOv020_CommandQueue.step++;
    }
    if (Ov020_IsScreenCommandBusy(11) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
