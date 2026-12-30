#include "game/ov020_command.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void Ov020_UpdateDuelRecordMax(int id, int value);

void Ov020_CommandShowChainLink(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.current.a;
    int linkNumber = gOv020_CommandQueue.current.b;

    if (gOv020_CommandQueue.step == 0) {
        Ov020_StartScreenCommand(0x2e, player, area, linkNumber);
        Ov020_UpdateDuelRecordMax(0xf, linkNumber);
        gOv020_CommandQueue.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x2e) == 0) {
            gOv020_CommandQueue.active = 0;
        }
    }
}
