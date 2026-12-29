#include "game/ov020_command.h"
#include "game/ov020_display_commands.h"
#include "game/ov020_screen.h"

#include "game/ov020_screen_command.h"

void Ov020_CommandFlipDeckTopDisplay(void) {
    int player;
    int step;
    int area;

    player = ((unsigned short)COMMAND.p & 0x8000) ? 1 : 0;
    step = COMMAND_QUEUE.step;
    area = (unsigned short)COMMAND.a;
    switch (step) {
    case 0:
        Ov020_StartScreenCommand(0x15, player, area, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x15) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
