#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartSelectAndSendSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224c068(effect->player, 1, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222a3dc(Ov020_EffectFitsSlot);
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            int player = data_ov020_0227fc6c.selectedPlayer;
            int slot = data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex;

            effect->targets[1] = Ov020_GetSlot(player, slot)->card.id;
            Ov020_SendSlotToGrave(effect, player, slot);
            return 1;
        }
        gOv020_Chain.startState--;
        return 0;
    default:
        return 1;
    }
}
