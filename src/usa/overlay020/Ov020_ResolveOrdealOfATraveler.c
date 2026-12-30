#include "../game/ov020_prompt.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_request_values.h"

extern void Ov020_RequestRandomHandIndexOrRemoval(int player, int value);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern int func_ov020_021eaff4(int id, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveOrdealOfATraveler(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            return 0;
        }
        Ov020_RequestRandomHandIndexOrRemoval(effect->player, 0);
        return 0x7f;
    case 0x7f:
        gOv020_Chain.resolveValue = data_ov020_0228066c.replyValues[0];
        Ov020_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7e;
    case 0x7e:
        Ov020_FormatText(text, 0x108, (const char *)func_ov020_021eaff4(effect->id, data_ov020_0228066c.replyValues[0]));
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(text));
        return 0x7d;
    case 0x7d: {
        int id;
        int matches;

        Ov020_QueueShowHandCard(effect->player,
                gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue].index * 2
                + gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue].player);
        id = gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue].id;
        matches = 0;
        switch (data_ov020_0228066c.replyValues[0]) {
        case 0:
            matches = Card_IsMonster(id);
            break;
        case 1:
            matches = Card_GetType(id) == 0x16;
            break;
        case 2:
            matches = Card_GetType(id) == 0x17;
            break;
        }
        if (!matches) {
            Ov020_ReturnSlotToHand(effect, gOv020_Battle.player, gOv020_Battle.slot);
        }
        return 0;
    }
    }
    return 0;
}
