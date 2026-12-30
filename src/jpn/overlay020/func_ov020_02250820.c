#include "../game/ov020_effect.h"

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanStillEnterBattlePhase(int player);

int func_ov020_02250820(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count = Ov020_CountListableCards(effect->player, effect->id, 0);
    int zones = Ov020_CountFreeMonsterZones(effect->player);

    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (count >= zones) {
        count = zones;
    }
    return count >= 2;
}
