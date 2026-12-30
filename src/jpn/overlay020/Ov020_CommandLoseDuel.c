#include "../game/ov020_player_fields.h"
#include "../game/ov020_command.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"

extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_02255098(int kind, int a, int b, int c);

void Ov020_CommandLoseDuel(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int draw = gOv020_CommandQueue.current.a == 0 ? 1 : 0;

    switch (gOv020_CommandQueue.step) {
    case 0:
        func_ov020_02255098(0x30, player, draw, 0);
        func_ov020_02255098(0xd, player, 0, 0);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x30) != 0) {
            return;
        }
        gOv020_Duel.players[player & 1].lifePoints = 0;
        if (draw == 0) {
            gOv020_DuelInfo.result = 1;
        } else {
            data_ov020_0227e9f8[(1 - player) & 1].value = 1;
        }
        gOv020_CommandQueue.active = 0;
        return;
    }
}
