#include "../game/ov020_command.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_CommandShowFinalCountdownWin(void) {
    int winner = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        func_ov020_02255320(0x3c, winner, 0, 0);
        COMMAND_QUEUE.step += 1;
    } else {
        if (Ov020_IsScreenCommandBusy(0x3c) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
