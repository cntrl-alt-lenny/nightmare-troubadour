#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_player_fields.h"

extern void func_ov020_021d3150(int player, int handIndex);
extern int func_ov020_021b7d8c(void);

int Ov020_StartRopeOfLife(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    switch (gOv020_Chain.startState) {
    case 0:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            gOv020_Chain.startState++;
            return 0;
        }
        func_ov020_021d3150(effect->player, 0);
        return 0;
    case 1:
        Ov020_CountListableCards(effect->player, effect->id, 0);
        for (i = 0; i < func_ov020_021b7d8c(); i++) {
            Ov020CardWord *ownerCard = Ov020_GetListCard(i);
            Ov020CardWord *indexCard = Ov020_GetListCard(i);

            effect->targets[i] = indexCard->index * 2 + ownerCard->player;
        }
        effect->choiceCount = (u16)func_ov020_021b7d8c();
        break;
    }
    return 1;
}
