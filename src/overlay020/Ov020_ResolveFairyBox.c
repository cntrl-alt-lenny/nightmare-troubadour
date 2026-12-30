#include "game/ov020_prompt.h"
#include "game/ov020_duel.h"
#include "game/ov020_battle.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_RequestCoinToss(int player, int slot, int arg2, int arg3);

int Ov020_ResolveFairyBox(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->event != 0x12 && effect->event != 0x13) {
            return 0;
        }
        if (gOv020_Battle.player == effect->player) {
            return 0;
        }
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
        if (data_ov020_02282a4c.unk6e != 0) {
            Ov020_QueueAddSlotEffect(gOv020_Battle.player, gOv020_Battle.slot,
                                     (u16)((u8)effect->player | ((u8)effect->slot << 8)), 7, 0);
        }
        return 0xa;
    }
    return 0;
}
