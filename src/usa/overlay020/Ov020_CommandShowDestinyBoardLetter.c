#include "../game/ov020_command.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_CommandShowDestinyBoardLetter(void) {
    int player = COMMAND_PLAYER;
    int step = COMMAND_QUEUE.step;
    u16 ordinal = COMMAND.a;
    u16 slot = COMMAND.b;

    if (step == 0) {
        func_ov020_02255320(0x3b, player, slot, ordinal);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x3b) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
