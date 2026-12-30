#include "game/ov020_command.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void Ov020_SetDuelRecord(int id, int value);

void Ov020_CommandShowFriendshipScreen(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int stage = gOv020_CommandQueue.current.a;

    if (gOv020_CommandQueue.step == 0) {
        Ov020_StartScreenCommand(0x39, player, stage, 0);
        gOv020_CommandQueue.step++;
        return;
    }
    if (Ov020_IsScreenCommandBusy(0x39) != 0) {
        return;
    }
    if (stage != 0) {
        Ov020_SetDuelRecord(0x33, 1);
    }
    gOv020_CommandQueue.active = 0;
}
