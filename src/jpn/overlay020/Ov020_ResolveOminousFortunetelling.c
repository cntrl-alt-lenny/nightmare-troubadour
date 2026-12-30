#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

#include "../game/ov020_costs.h"

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern void Ov020_RequestRandomHandIndexOrRemoval(int player, int value);
extern void func_ov020_021b675c(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);

int Ov020_ResolveOminousFortunetelling(Ov020Effect *effect, Ov020Effect *context) {
    int result;
    int id;
    Ov020CardWord *card;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest(effect, context) == 0) {
            return 0;
        }
        Ov020_RequestRandomHandIndexOrRemoval(1 - effect->player, 0);
        return 0x7f;
    case 0x7f:
        gOv020_Chain.targetIndex = data_ov020_022803cc.replyValues[0];
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227f9cc.dialogResult = 0;
        } else {
            func_ov020_021b675c(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 0xf);
        }
        return 0x7e;
    case 0x7e:
        effect->targets[0] = data_ov020_0227f9cc.dialogResult;
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, data_ov020_0227f9cc.dialogResult);
        return 0x7d;
    case 0x7d:
        card = &gOv020_Duel.players[(1 - effect->player) & 1].hand[gOv020_Chain.targetIndex];
        Ov020_QueueShowHandCard(1 - effect->player, card->index * 2 + card->player);
        id = gOv020_Duel.players[(1 - effect->player) & 1].hand[gOv020_Chain.targetIndex].id;
        result = 0;
        switch (effect->targets[0]) {
        case 0:
            result = Card_IsMonster(id);
            break;
        case 1:
            result = Card_GetType(id) == 0x16;
            break;
        case 2:
            result = Card_GetType(id) == 0x17;
            break;
        }
        if (result) {
            Ov020_DealEffectDamage(effect, 1 - effect->player, 700);
        }
        return 0;
    }
    return 0;
}
