#include "../game/ov020_battle.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

int Ov020_CanActivateOnDefenceExceedingAttack(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int defendingPlayer = 1 - data_ov020_0227f9cc.turnPlayer;
    u32 event = effect->event;
    Ov020BattleCard *defender = &data_ov020_0227d2c8[defendingPlayer];
    u16 *stats = effect->stats;

    if (event == 0xd && effect->player == defendingPlayer) {
        if (defender->mode != 0 && stats[0] < stats[1]) {
            return 1;
        }
    }
    return 0;
}
