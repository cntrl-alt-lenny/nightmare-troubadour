#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueSetHandOpen(int player, int open);
extern int Card_IsMonster(int id);
extern void func_ov020_021d2b18(int player, Ov020CardWord *card, int a);

int Ov020_ResolveRoyalTribute(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_QueueSetHandOpen(effect->player, 1);
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        gOv020_Chain.resolveValue = 0;
        return 0x7f;
    case 0x7f: {
        u32 i;
        int player = data_ov020_0227f9cc.turnPlayer ^ gOv020_Chain.resolveValue;

        i = 0;
        if (i < gOv020_HandCounts[player & 1].value) {
            do {
                if (Card_IsMonster(gOv020_Duel.players[player & 1].hand[i].id)) {
                    func_ov020_021d2b18(player, &gOv020_Duel.players[player & 1].hand[i],
                                        player != effect->player ? 1 : 0);
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].handCount);
        }
        gOv020_Chain.resolveValue++;
        return gOv020_Chain.resolveValue < 2 ? 0x7f : 0x7e;
    }
    case 0x7e:
        Ov020_QueueSetHandOpen(effect->player, 0);
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
