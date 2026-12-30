#include "../game/ov020_command.h"
#include "../game/ov020_battle.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_CommandCancelBattleDamage(void) {
    int player = COMMAND_PLAYER;
    int i;
    char *cursor = (char *)&BATTLE;

    for (i = 0; i < 2; i++, cursor += sizeof(Ov020BattleDamage)) {
        if (player == ((Ov020Battle *)cursor)->damage[0].target) {
            gOv020_BattleDamage[i].amount = 0;
            break;
        }
    }
    func_ov020_02255320(15, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
