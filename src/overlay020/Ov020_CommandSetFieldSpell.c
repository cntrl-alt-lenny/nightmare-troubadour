#include "game/ov020_command.h"
#include "game/ov020_duel.h"

extern int func_ov020_021c4b44(int cardId);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandSetFieldSpell(void) {
    u16 cardId = gOv020_CommandQueue.current.a;

    gOv020_Duel.fieldSpell = func_ov020_021c4b44(cardId);
    if (gOv020_CommandQueue.step == 0) {
        gOv020_CommandQueue.step++;
        Ov020_StartScreenCommand(6, cardId, 0, 0);
        return;
    }
    if (Ov020_IsScreenCommandBusy(6) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
