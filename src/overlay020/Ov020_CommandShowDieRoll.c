#include "game/ov020_command.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandShowDieRoll(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int source = gOv020_CommandQueue.current.a;
    int roll = gOv020_CommandQueue.current.b;

    if (gOv020_CommandQueue.step == 0) {
        Ov020_StartScreenCommand(0x38, player, source, roll);
        gOv020_CommandQueue.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x38) == 0) {
            gOv020_CommandQueue.active = 0;
        }
    }
}
