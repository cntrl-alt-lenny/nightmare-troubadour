#include "../game/ov020_turn_view.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_request.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartTypeZeroMagicCrusher(Ov020Effect *self, Ov020Effect *arg) {
    switch (gOv020_Chain.startState) {
    case 0:
        if (self->category == 3) {
            data_ov020_0227fc6c.dialogResult = 1;
        } else if (Ov020_CanActivateDiscardSpellOrPlay(self, arg) == 2) {
            if (gOv020_PlayerTypes[self->player] == 1) {
                data_ov020_0227fc6c.dialogResult = 0;
            } else {
                Ov020_AskYesNo(0x10e);
            }
        } else {
            data_ov020_0227fc6c.dialogResult = 0;
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        self->discardChoice = data_ov020_0227fc6c.dialogResult;
        if (data_ov020_0227fc6c.dialogResult == 0) return 1;
        Ov020_RequestDiscardAsCost(self->player, 1, 0, 1);
        return 1;
    }
    return 0;
}
