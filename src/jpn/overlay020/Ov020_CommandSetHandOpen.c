#include "../game/ov020_duel.h"
#include "game/ov020_areas.h"
#include "../game/ov020_command.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255098(int command, int first, int second, int third);

void Ov020_CommandSetHandOpen(void) {
    int player = COMMAND_PLAYER;
    int open = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov020_SetPlayerFlag(player, 1, open);
        func_ov020_02255098(0x12, player, open, 0);
        if (open != 0) {
            Ov020_GetSlot(player, PLAYER_EFFECTS)->flags |= 4;
        }
        COMMAND_QUEUE.step += 1;
        break;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x12) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
