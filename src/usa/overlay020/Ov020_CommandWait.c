#include "../game/ov020_command.h"
#include "../game/ov020_display_commands.h"

void Ov020_CommandWait(void) {
    unsigned int elapsed = COMMAND_QUEUE.ticks;

    COMMAND_QUEUE.ticks = elapsed + 1;
    if (elapsed >= COMMAND.a) {
        COMMAND_QUEUE.active = 0;
    }
}
