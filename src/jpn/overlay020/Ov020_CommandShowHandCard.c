#include "../game/ov020_player.h"
#include "game/ov020_areas.h"
#include "../game/ov020_command.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255098(int command, int first, int second, int third);

void Ov020_CommandShowHandCard(void) {
    int player;
    int handIndex;
    u16 copy;

    player = COMMAND_PLAYER;
    copy = COMMAND.a;
    handIndex = Ov020_FindInHand(player, copy);

    switch (COMMAND_QUEUE.step) {
    case 0:
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (handIndex >= 0) {
            func_ov020_02255098(0x11, player, handIndex, 0);
            Ov020_GetSlot(player, PLAYER_EFFECTS)->flags |= 4;
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x11) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
