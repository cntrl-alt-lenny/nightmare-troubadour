#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_command.h"

extern unsigned long long _u32_div_f(unsigned int dividend, unsigned int divisor);
#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_CommandCycleHandHighlight(void) {
    int side = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;

    unsigned int handCount =
            gOv020_HandCounts[side & 1].value;
    if (handCount < 2) {
        COMMAND_QUEUE.active = 0;
        return;
    }
    {
        unsigned int ticks = COMMAND_QUEUE.ticks;
        if (ticks > 0x20) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        COMMAND_QUEUE.ticks = ticks + 1;
        {
            unsigned long long division = _u32_div_f(ticks >> 1, handCount);
            func_ov020_02255320(7, side, 0xb, (int)(division >> 32));
        }
    }
}
