#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void Ov020_AddToDuelRecord(int id, int amount);

void Ov020_CommandShowFusion(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.current.a;
    int fusionCopy = gOv020_CommandQueue.current.b;

    switch (gOv020_CommandQueue.step) {
    case 0:
        Ov020_StartScreenCommand(0x3e, player, cardId, 0);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x3e) != 0) {
            return;
        }
        Ov020_StartScreenCommand(0x35, player, cardId, fusionCopy);
        gOv020_CommandQueue.step++;
        return;
    default:
        if (Ov020_IsScreenCommandBusy(0x35) != 0) {
            return;
        }
        if (player == gOv020_DuelInfo.localPlayer) {
            Ov020_AddToDuelRecord(0xd, 1);
        }
        gOv020_CommandQueue.active = 0;
        return;
    }
}
