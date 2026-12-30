#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_0220f760(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int index;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->choiceCount != 0) {
            index = Ov020_FindInGrave(effect->player, effect->targets[effect->choiceCount - 1]);
            if (index >= 0) {
                Ov020_QueueMoveCopyGraveToDeck(effect->player,
                        gOv020_Duel.players[effect->player & 1].grave[index].player
                                + gOv020_Duel.players[effect->player & 1].grave[index].index * 2, 1);
            }
            effect->choiceCount--;
            return 0x80;
        }
        return 0x7f;
    case 0x7f:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
