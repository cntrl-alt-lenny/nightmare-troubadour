#include "../game/ov020_command.h"
#include "../game/ov020_battle.h"

void Ov020_CommandCalculateBattleDamage(void) {
    Ov020_RefreshBattleStats(0);
    Ov020_CalculateLiveBattleDamage(0);
    COMMAND_QUEUE.active = 0;
}
