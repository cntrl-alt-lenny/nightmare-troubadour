#include "../game/ov020_command.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02255098(int kind, int a, int b, int c);

void Ov020_CommandChangeTurn(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;

    data_ov020_0227f9cc.turnPlayer ^= 1;
    data_ov020_0227f9cc.turnCount += 1;
    data_ov020_0227f9cc.turnStep = 0;
    data_ov020_0227f9cc.stepState = 0;
    data_ov020_0227f9cc.phase = 7;
    func_ov020_02255098(5, 1 - player, 0, 0);
    gOv020_CommandQueue.active = 0;
}
