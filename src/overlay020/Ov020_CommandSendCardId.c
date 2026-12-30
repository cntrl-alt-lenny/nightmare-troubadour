#include "game/ov020_command.h"
#include "game/ov020_display_commands.h"

#include "game/ov020_screen_command.h"

void Ov020_CommandSendCardId(void) {
    Ov020_StartScreenCommand(54, COMMAND.a, 0, 0);
    COMMAND_QUEUE.active = 0;
}
