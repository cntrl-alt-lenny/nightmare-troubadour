#include "../game/ov020_command.h"

extern int func_ov020_02255098(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandSendFlipNotice(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.current.a;
    int battle = gOv020_CommandQueue.current.b;

    if (gOv020_CommandQueue.step == 0) {
        func_ov020_02255098(0x42, player, cardId, battle);
        gOv020_CommandQueue.step++;
    }
    if (Ov020_IsScreenCommandBusy(0x42) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
