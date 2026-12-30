#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern void Ov020_QueueMoveCopyHandToDeck(int player, int index, int onTop);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov020_QueueDeckShuffle(int player);
extern int Ov020_QueueEffectDraw(int player, int count);
extern int func_ov020_021fbca4(int player, int area, int filter);

int Ov020_ResolveLightenTheLoad(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    u32 i;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        i = 0;
        if (i < gOv020_HandCounts[player & 1].value) {
            do {
                if (Ov020_CountListableCards(player, effect->id, i) != 0) {
                    return 0x7f;
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].handCount);
        }
        return 0;
    case 0x7f:
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(effect->player,effect->id, func_ov020_021fbca4);
        } else {
            Ov020_ShowPrompt(player, 0x1f);
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        return 0x7e;
    case 0x7e:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7f;
        }
        gOv020_Chain.targetIndex = data_ov020_0228204c.selectedIndex;
        return 0x7d;
    case 0x7d: {
        Ov020CardWord *card = &gOv020_Duel.players[player & 1].hand[gOv020_Chain.targetIndex];

        Ov020_QueueShowHandCard(player, card->player + card->index * 2);
        Ov020_QueueMoveCopyHandToDeck(player, gOv020_Chain.targetIndex, 1);
        return 0x7c;
    }
    case 0x7c:
        Ov020_QueueSetPlayerFlag(player, 2, 0);
        Ov020_QueueDeckShuffle(player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueEffectDraw(effect->player, 1);
        return 0;
    }
    return 0;
}
