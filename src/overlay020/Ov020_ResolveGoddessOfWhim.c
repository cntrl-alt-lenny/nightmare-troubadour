#include "game/ov020_prompt.h"
#include "game/ov020_duel.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);

int Ov020_ResolveGoddessOfWhim(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = Ov020_Random(2);
        } else {
            Ov020_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov020_RequestCoinToss(effect->player, effect->slot, 1, data_ov020_0228204c.dialogResult == 0);
        return 0x7e;
    case 0x7e:
        Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 2, data_ov020_02282a4c.unk6e);
        return 0xa;
    }
    return 0;
}
