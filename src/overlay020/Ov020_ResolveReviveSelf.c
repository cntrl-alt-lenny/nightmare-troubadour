#include "game/ov020_duel.h"
#include "game/ov020_effect.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveReviveSelf(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int graveIndex;

    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    graveIndex = Ov020_FindInGrave(effect->player, effect->copy);
    if (graveIndex >= 0) {
        if (Ov020_CanSpecialSummonFromGrave(effect->player, effect->player, graveIndex) != 0) {
            Ov020_StartSpecialSummonAskPosition(effect->player,
                    &gOv020_Duel.players[effect->player & 1].grave[graveIndex], 1,
                    (effect->id << 16) | 0x20);
        }
    }
    return 0;
}
