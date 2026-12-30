#include "../game/ov020_chain_state.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFieldCardsIncludingBattle(int player);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void Ov020_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSpatialCollapse(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = gOv020_Chain.resolveValue;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = data_ov020_0227f9cc.turnPlayer;
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFieldCardsIncludingBattle(player) <= 5) {
            return 0x78;
        }
        Ov020_RequestCardPrompt(player, effect->id);
        return 0x7e;
    case 0x7e:
        if (Ov020_CountFieldCardsIncludingBattle(player) <= 5) {
            return 0x78;
        }
        Ov020_RequestChooseEffectTarget(player, effect->id, (u16)((u8)effect->player | ((u8)effect->slot << 8)));
        return 0x7d;
    case 0x7d:
        Ov020_SendSlotToGrave(effect, player, (data_ov020_022803cc.replyValues[0] >> 8) & 0xff);
        return 0x7e;
    case 0x78:
        if (player == data_ov020_0227f9cc.turnPlayer) {
            gOv020_Chain.resolveValue = player ^ 1;
            return 0x7f;
        }
        return 0;
    }
    return 0;
}
