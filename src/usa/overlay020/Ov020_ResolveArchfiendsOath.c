#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueShowTargetAtDeckTop(int player);
extern int Card_HasSameName(int first, int second);
extern int func_ov020_021d2604(int player, Ov020CardWord *card);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);

int Ov020_ResolveArchfiendsOath(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_QueueFlipDeckTopDisplay(effect->player);
        Ov020_QueueShowTargetAtDeckTop(effect->player);
        if (Card_HasSameName(gOv020_Duel.players[effect->player & 1].deck[0].id,
                effect->targets[0]) != 0) {
            func_ov020_021d2604(effect->player, &gOv020_Duel.players[effect->player & 1].deck[0]);
        } else {
            Ov020_SendDeckTopToGrave(effect->player, 1, 0);
        }
        return 0;
    }
    return 0;
}
