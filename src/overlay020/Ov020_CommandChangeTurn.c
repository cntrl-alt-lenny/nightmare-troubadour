#include "game/ov020_command.h"
#include "game/ov020_turn_view.h"

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_CommandChangeTurn(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    data_ov020_0228204c.turnPlayer ^= 1;
    data_ov020_0228204c.turnCount += 1;
    data_ov020_0228204c.turnStep = 0;
    data_ov020_0228204c.stepState = 0;
    data_ov020_0228204c.phase = 7;
    Ov020_StartScreenCommand(5, 1 - player, 0, 0);
    gOv020_CommandQueue.active = 0;
}
