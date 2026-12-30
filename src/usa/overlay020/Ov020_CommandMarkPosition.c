#include "../game/ov020_command.h"
#include "../game/ov020_display_commands.h"

/* The marker search looks for this command and its first argument. */
void Ov020_CommandMarkPosition(void) {
    COMMAND_QUEUE.active = 0;
}
