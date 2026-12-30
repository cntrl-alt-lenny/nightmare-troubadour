#include "game/ov020_duel.h"
#include "game/ov020_effect.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int owner, int index);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveReviveGraveTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;
    int index;

    if (Ov020_CountFreeMonsterZones(player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        index = Ov020_FindInGrave(player, effect->targets[0]);
        if (index >= 0 && Ov020_CanSpecialSummonFromGrave(player, player, index) != 0) {
            Ov020_StartSpecialSummonAskPosition(player, &gOv020_Duel.players[player & 1].grave[index], 1, effect->id << 16);
        }
    }
    return 0;
}
