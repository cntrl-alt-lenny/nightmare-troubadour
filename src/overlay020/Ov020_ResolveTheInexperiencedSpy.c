#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area);

extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int Ov020_GetOpponentHandAction(int player, int area);
extern void Ov020_QueueShowTargetCopy(int player, int slot, int value);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern void Ov020_QueueShowHandCard(int player, int copy);

int Ov020_ResolveTheInexperiencedSpy(Ov020Effect *effect) {
    int side;
    int target = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    side = effect->player;
    if (target == side) {
        return 0;
    }
    if (gOv020_HandCounts[(1 - side) & 1].value == 0) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_ShowPrompt(side, 0xf4);
        func_ov020_0222c5a4(Ov020_GetOpponentHandAction);
        return 0x7f;
    case 0x7f:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x80;
        } else {
            int picked = data_ov020_0228204c.selectedPlayer;
            Ov020CardWord *hand = gOv020_Duel.players[picked & 1].hand;
            int index = data_ov020_0228204c.selectedIndex;

            Ov020_QueueShowTargetCopy(picked, 0xb, hand[index].index * 2 + hand[index].player);
            func_ov020_021ddb08(picked, hand[index].id);
            Ov020_QueueShowHandCard(picked, hand[index].index * 2 + hand[index].player);
        }
        return 0;
    }
    return 0;
}
