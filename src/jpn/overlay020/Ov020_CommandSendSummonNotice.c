#include "../game/ov020_command.h"

extern int func_ov020_02255098(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandSendSummonNotice(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.current.a;
    int summonCode = gOv020_CommandQueue.current.c;

    if (gOv020_CommandQueue.step == 0) {
        func_ov020_02255098(0x3d, player, cardId, summonCode);
        gOv020_CommandQueue.step++;
    }
    if (Ov020_IsScreenCommandBusy(0x3d) == 0) {
        func_ov020_02255098(8, 0, 0, 0);
        gOv020_CommandQueue.active = 0;
    }
}
