#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"

extern int func_ov020_021c4a50(int player, int slot);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);

int Ov020_CanActivateMagiciansCircle(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int i;

    if (effect->event != 0x12) {
        return 0;
    }
    if (func_ov020_021c4a50(gOv020_Battle.player, gOv020_Battle.slot) != 0x12) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (gOv020_Duel.players[i & 1].deckCount != 0 && Ov020_CanSpecialSummon(i) != 0 &&
                Ov020_CountFreeMonsterZones(i) != 0) {
            return 1;
        }
    }
    return 0;
}
