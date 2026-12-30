#include "../game/ov020_request.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_021bc84c(int arg0, int arg1);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveEctoplasmer(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player;
    int slot;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        Ov020_RequestChooseEffectTarget(data_ov020_0227fc6c.turnPlayer, effect->id, effect->player);
        return 0x7f;
    case 0x7f:
        player = (u8)data_ov020_0228066c.replyValues[0];
        slot = (u8)(data_ov020_0228066c.replyValues[0] >> 8);
        Ov020_TributeOwnSlot(player, slot);
        Ov020_DealEffectDamage(effect, 1 - data_ov020_0227fc6c.turnPlayer,
                (func_ov020_021bc84c(player, slot) + 1) >> 1);
        return 0;
    }
    return 0;
}
