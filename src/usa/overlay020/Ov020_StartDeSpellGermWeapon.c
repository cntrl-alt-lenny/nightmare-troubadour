#include "../game/ov020_chain.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_TributeOwnSlot(int player, int slot);

int Ov020_StartDeSpellGermWeapon(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count = gOv020_Duel_DeckCount[(1 - effect->player) & 1].value;

    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x74);
        effect->targets[2] = 0;
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        if (effect->targets[2] >= count) {
            return 1;
        }
        func_ov020_0222a3dc(Ov020_EffectFitsSlot);
        gOv020_Chain.startState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked()) {
            Ov020_TributeOwnSlot(data_ov020_0227fc6c.selectedPlayer,
                    data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
            effect->targets[2]++;
            gOv020_Chain.startState--;
            return 0;
        }
        if (effect->targets[2] != 0) {
            return 1;
        }
        gOv020_Chain.startState--;
        return 0;
    }
    return 0;
}
