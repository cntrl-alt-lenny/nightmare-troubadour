#include "game/ov020_command.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandShowCoinTosses(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int source = gOv020_CommandQueue.current.a;
    u16 choices = gOv020_CommandQueue.current.b;
    int count = choices & 0xff;
    int side = (choices >> 8) & 0xff;
    int results = gOv020_CommandQueue.current.c;

    if (gOv020_CommandQueue.step == 0) {
        Ov020_StartScreenCommand(0x37, (u16)((u8)player | ((u8)source << 8)),
                                 (u16)((u8)count | ((u8)side << 8)), results);
        gOv020_CommandQueue.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x37) == 0) {
            gOv020_CommandQueue.active = 0;
        }
    }
}
