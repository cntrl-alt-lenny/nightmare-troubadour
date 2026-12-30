#include "../game/ov020_command.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_screen.h"

#include "../game/ov020_screen_command.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_CommandShowBattleDamage(void) {
    int firstAmount = COMMAND.a;
    int secondAmount = COMMAND.b;
    int firstFlags = COMMAND.c & 0xff;
    int secondFlags = COMMAND.c >> 8;

    if (COMMAND_QUEUE.step == 0) {
        Ov020_RefreshBattleStats(0);
        Ov020_CalculateLiveBattleDamage(0);
        func_ov020_02255320(12, firstAmount, secondAmount,
                (unsigned short)((unsigned char)firstFlags | ((unsigned char)secondFlags << 8)));
        COMMAND_QUEUE.step++;
    }
    if (Ov020_IsScreenCommandBusy(12) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
