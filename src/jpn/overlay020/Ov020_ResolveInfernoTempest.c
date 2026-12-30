#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_022293b0(Ov020Effect *effect, Ov020Effect *context);
extern void Ov020_BeginEventGroup(void);
extern int Card_IsMonster(int id);
extern void func_ov020_021d98c4(int player, int cardId, int all, int opposing);
extern void func_ov020_021d25f0(int player, Ov020CardWord *record, int opposing);
extern void Ov020_EndEventGroup(void);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveInfernoTempest(Ov020Effect *effect, Ov020Effect *context) {
    int player = gOv020_Chain.targetIndex;
    int i, id;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (!func_ov020_022293b0(effect, context)) {
            return 0;
        }
        gOv020_Chain.targetIndex = data_ov020_0227f9cc.turnPlayer;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        int side = player & 1;
        i = 0;
        if (i < gOv020_Duel_DeckCount[side].value) {
            do {
                id = gOv020_Duel.players[side].deck[i].id;
                if (Card_IsMonster(id)) {
                    func_ov020_021d98c4(player, (u16)id, 0, player != effect->player);
                    return 0x7f;
                }
            } while (++i < gOv020_Duel.players[side].deckCount);
        }
        return 0x7e;
    }
    case 0x7e: {
        int side = player & 1;
        for (i = gOv020_Duel_GraveCount[side].value - 1; i >= 0; i--) {
            if (Card_IsMonster(gOv020_Duel.players[side].grave[i].id)) {
                func_ov020_021d25f0(player, &gOv020_Duel.players[side].grave[i],
                                    player != effect->player);
                return 0x7e;
            }
        }
        return 0x78;
    }
    case 0x78:
        gOv020_Chain.targetIndex = 1 - gOv020_Chain.targetIndex;
        if (gOv020_Chain.targetIndex != data_ov020_0227f9cc.turnPlayer) {
            return 0x7f;
        }
        Ov020_EndEventGroup();
        return 0x64;
    case 0x64:
        Ov020_RequestShowOtherDeck(1 - data_ov020_0227f9cc.turnPlayer);
        return 0x63;
    case 0x63:
        Ov020_RequestShowOtherDeck(data_ov020_0227f9cc.turnPlayer);
        return 0x62;
    case 0x62:
        Ov020_QueueDeckShuffle(data_ov020_0227f9cc.turnPlayer);
        return 0x61;
    case 0x61:
        Ov020_QueueDeckShuffle(1 - data_ov020_0227f9cc.turnPlayer);
        return 0;
    default:
        return 0;
    }
}
