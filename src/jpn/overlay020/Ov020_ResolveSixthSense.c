#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_request.h"

int Ov020_ResolveSixthSense(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        /* The prompt takes two die faces. The computer chooses 5 and 6. */
        if (gOv020_PlayerTypes[self->player] == 1) {
            data_ov020_0227f9cc.dialogResult = 0x60;
        } else {
            Ov020_AskForDieFaces(0x128, 2);
        }
        return 0x7f;
    case 0x7f:
        gOv020_Chain.resolveFlags = data_ov020_0227f9cc.dialogResult;
        Ov020_RequestCardPromptWithValue(1-self->player, self->id, data_ov020_0227f9cc.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov020_RequestDieRoll(1-self->player, -1);
        return 0x7d;
    case 0x7d: {
        int index = data_ov020_022803cc.replyValues[0];
        unsigned int flags = gOv020_Chain.resolveFlags;
        if (flags & (1 << index)) {
            Ov020_QueueEffectDraw(self->player, index);
        } else {
            Ov020_SendDeckTopToGrave(self->player, index, 0);
        }
        return 0;
    }
    default: return 0;
    }
}
