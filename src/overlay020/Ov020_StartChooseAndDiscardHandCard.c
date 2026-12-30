#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_021fbca4(int player, int slot, int index);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern void func_ov020_021d520c(int player, int handIndex);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int func_ov020_021c6078(int player, int copy);

int Ov020_StartChooseAndDiscardHandCard(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x29);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, 2, func_ov020_021fbca4);
        } else {
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            int player = data_ov020_0228204c.selectedPlayer;
            int index = data_ov020_0228204c.selectedIndex;

            func_ov020_021d520c(player, index);
            switch (effect->id) {
            case 0x1727:
                Ov020_StartMarkOncePerTurn(effect, previous);
                break;
            case 0x18cb:
                effect->targets[2] = func_ov020_021c6078(player,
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
