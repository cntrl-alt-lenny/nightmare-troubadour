#include "../game/ov020_command.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

/* Screen 0x2f takes the link number during chain resolution. */
void Ov020_CommandShowResolvingLink(void) {
    int player = COMMAND_PLAYER;
    int step = COMMAND_QUEUE.step;
    u16 location = COMMAND.a;
    u16 linkNumber = COMMAND.b;

    if (step == 0) {
        func_ov020_02255320(0x2f, player, location, linkNumber);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x2f) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
