#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_CountInHand(int player, int cardId);
extern int Card_HasSameName(int first, int second);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov020_ResolveDiscardDeclaredNameOrRandom(Ov020Effect *effect, Ov020Effect *previous) {
    u32 i;
    int id = effect->targets[0];

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        return Ov020_CountInHand(1 - effect->player, (u16)id) != 0 ? 0x7f : 0x78;
    case 0x7f:
        i = 0;
        if (i < gOv020_HandCounts[(1 - effect->player) & 1].value) {
            do {
                if (Card_HasSameName(gOv020_Duel.players[(1 - effect->player) & 1].hand[i].id, id) != 0) {
                    Ov020_DiscardHandCard(1 - effect->player, i, 1);
                }
                i++;
            } while (i < gOv020_Duel.players[(1 - effect->player) & 1].handCount);
        }
        return 0;
    case 0x78:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        Ov020_ShowPrompt(effect->player, 0x11);
        return 0x77;
    case 0x77:
        Ov020_RequestRandomDiscard(effect->player, 0, 1);
        return 0x76;
    case 0x76:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
