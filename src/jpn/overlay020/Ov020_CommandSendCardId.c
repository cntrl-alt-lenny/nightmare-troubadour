#include "../game/ov020_command.h"
#include "../game/ov020_display_commands.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255098(int command, int first, int second, int third);

void Ov020_CommandSendCardId(void) {
    func_ov020_02255098(54, COMMAND.a, 0, 0);
    COMMAND_QUEUE.active = 0;
}
