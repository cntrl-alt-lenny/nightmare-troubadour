#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_piles.h"

extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveFairyOfTheSpring(Ov020Effect *effect) {
    int index;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        index = Ov020_FindInGrave(effect->player, effect->targets[0]);
        if (index < 0) {
            return 0;
        }
        Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &gOv020_Duel.players[effect->player & 1].grave[index]);
        return 0x7f;
    case 0x7f:
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, effect->targets[0]);
        return 0;
    }
    return 0;
}
