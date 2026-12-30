#include "game/ov020_duel.h"
#include "game/ov020_effect.h"

extern int Ov020_CanActivateReviveUnmarkedSelf(Ov020Effect *effect, Ov020Effect *context);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveTwinHeadedBehemoth(Ov020Effect *effect, Ov020Effect *context) {
    int graveIndex;

    if (Ov020_CanActivateReviveUnmarkedSelf(effect, context) == 0) {
        return 0;
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 5, 0);
    graveIndex = Ov020_FindInGrave(effect->player, effect->copy);
    if (graveIndex >= 0 && Ov020_CanSpecialSummonFromGrave(effect->player, effect->player, graveIndex) != 0) {
        Ov020_StartSpecialSummonAskPosition(effect->player, &gOv020_Duel.players[effect->player & 1].grave[graveIndex], 1, 1);
    }
    return 0;
}
