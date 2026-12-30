#include "../game/ov020_command.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02255098(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void Ov020_SetDuelRecord(int id, int value);

void Ov020_EnterPhase(int phase) {
    Ov020Player *players;
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    if (gOv020_CommandQueue.step == 0) {
        func_ov020_02255098(4, player, phase, 0);
        players = (Ov020Player *)&gOv020_Duel;
        data_ov020_0227f9cc.phase = phase;
        Ov020_SetDuelRecord(0x1b, players[gOv020_DuelInfo.localPlayer & 1].lifePoints
                < players[(gOv020_DuelInfo.localPlayer ^ 1) & 1].lifePoints);
        gOv020_CommandQueue.step++;
        return;
    }
    if (Ov020_IsScreenCommandBusy(4) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
