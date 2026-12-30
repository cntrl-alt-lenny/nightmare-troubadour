#include "../game/ov020_screen.h"
#include "../game/ov020_command.h"

/* Screen 5 starts in the turn change command. */
void Ov020_CommandWaitForTurnDisplay(void) {
    if (Ov020_IsScreenCommandBusy(5) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
