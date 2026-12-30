#include "../game/ov020_command.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_CommandStartDuel(void) {
    if (COMMAND_QUEUE.step == 0) {
        func_ov020_02255320(1, 0, 0, 0);
        COMMAND_QUEUE.step += 1;
        return;
    }
    if (Ov020_IsScreenCommandBusy(1) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
