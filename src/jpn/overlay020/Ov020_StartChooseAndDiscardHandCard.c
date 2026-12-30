#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021f99a4(int player, int slot, int index);
extern void func_ov020_021d2f88(int player, int handIndex);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int func_ov020_021c3e78(int player, int copy);

int Ov020_StartChooseAndDiscardHandCard(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x29);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224b90c(effect->player, 2, func_ov020_021f99a4);
        } else {
            func_ov020_0222a1bc(func_ov020_021f99a4);
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            int player = data_ov020_0227f9cc.selectedPlayer;
            int index = data_ov020_0227f9cc.selectedIndex;

            func_ov020_021d2f88(player, index);
            switch (effect->id) {
            case 0x1727:
                Ov020_StartMarkOncePerTurn(effect, previous);
                break;
            case 0x18cb:
                effect->targets[2] = func_ov020_021c3e78(player,
                        gOv020_Duel.players[player & 1].hand[index].player +
                        gOv020_Duel.players[player & 1].hand[index].index * 2);
                break;
            }
            return 1;
        }
        gOv020_Chain.startState--;
        return 0;
    default:
        return 0;
    }
}
