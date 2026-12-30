#include "game/ov020_duel.h"
#include "game/ov020_effect.h"

extern int Ov020_FindInGrave(int player, int idx);
extern int func_ov020_021d48dc(Ov020Effect *effect, int player, Ov020CardWord *card);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveGraverobber(Ov020Effect *effect) {
    int graveIndex;
    Ov020CardWord *grave;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        graveIndex = Ov020_FindInGrave(1 - effect->player, effect->targets[0]);
        if (graveIndex >= 0) {
            grave = gOv020_Duel.players[(1 - effect->player) & 1].grave;
            func_ov020_021d48dc(effect, 1 - effect->player, &grave[graveIndex]);
            Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1,
                                       (u16)(grave[graveIndex].player + (grave[graveIndex].index << 1)));
        }
    }
    return 0;
}
