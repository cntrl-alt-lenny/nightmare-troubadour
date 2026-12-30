#include "game/ov020_command.h"
#include "game/ov020_duel.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_021bd400(void);

void Ov020_CommandClearTurnFlags(void) {
    int player;
    int i;

    Ov020_StartScreenCommand(0x45, (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0, 0, 0);
    for (player = 0; player < 2; player++) {
        for (i = 0; i <= 11; i++) {
            Ov020_GetSlot(player, i)->flags &= 0xffff;
        }
    }
    gOv020_Duel.flags &= 0xffff;
    for (player = 0; player < 2; player++) {
        for (i = 0; i < gOv020_Duel.players[player & 1].graveCount; i++) {
            gOv020_Duel.players[player & 1].grave[i].fromEarlierTurn = 1;
        }
        for (i = 0; i < gOv020_Duel.players[player & 1].removedCount; i++) {
            gOv020_Duel.players[player & 1].removed[i].fromEarlierTurn = 1;
        }
    }
    func_ov020_021bd400();
    gOv020_CommandQueue.active = 0;
}
