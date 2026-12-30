#include "game/ov020_command.h"
#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandShowDuelResult(void) {
    int sender = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int winner = gOv020_CommandQueue.current.a;

    if (gOv020_CommandQueue.step == 0) {
        if (sender == (gOv020_DuelInfo.localPlayer ^ 1)) {
            int flags[2];
            int i;

            switch (winner) {
            case 1:
                winner = 2;
                break;
            case 2:
                winner = 1;
                break;
            }
            flags[0] = gOv020_CommandQueue.current.b;
            flags[1] = gOv020_CommandQueue.current.c;
            for (i = 0; i < 2; i++) {
                int value = flags[i];

                gOv020_Duel.players[i & 1].unk24 = value & 1;
                gOv020_Duel.players[i & 1].unk28 = (value >> 1) & 1;
                gOv020_Duel.players[i & 1].unk30[0] = (value >> 2) & 1;
                gOv020_Duel.players[i & 1].unk30[1] = (value >> 3) & 1;
            }
        }
        Ov020_StartScreenCommand(2, winner, 0, 0);
        gOv020_CommandQueue.step++;
        return;
    }
    if (Ov020_IsScreenCommandBusy(2) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
