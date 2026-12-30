#include "../game/ov020_command.h"

extern int Card_IsMonster(int id);
extern int func_ov020_02255320(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandShowCardEffect(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.current.a;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (Card_IsMonster(cardId) != 0) {
            func_ov020_02255320(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x40) != 0) {
            return;
        }
        func_ov020_02255320(0x21, player, -1, cardId);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x21) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
