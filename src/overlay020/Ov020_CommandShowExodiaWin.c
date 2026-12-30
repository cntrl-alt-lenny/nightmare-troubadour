#include "game/ov020_command.h"
#include "game/ov020_display_commands.h"
#include "game/ov020_screen.h"

#include "game/ov020_screen_command.h"

void Ov020_CommandShowExodiaWin(void) {
    int winner = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        Ov020_StartScreenCommand(0x3a, winner, 0, 0);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x3a) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
