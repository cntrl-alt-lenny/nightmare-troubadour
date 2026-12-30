#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_QueueGainLifePoints(int side, int amount);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_BeginEventGroup(void);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(const char *text);
extern int Ov020_FindInDeckByName(int player, int cardId);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_EndEventGroup(void);

int func_ov020_021ffafc(Ov020Effect *effect) {
    char text[0x100];

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        switch (effect->id) {
        case 0x1339:
            Ov020_DealEffectDamage(effect, 1 - effect->player, 500);
            break;
        case 0x133a:
            Ov020_QueueGainLifePoints(effect->player, 1000);
            break;
        }
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0;
        }
        Ov020_BeginEventGroup();
    case 0x1b:
        if (Ov020_CountFreeMonsterZones(effect->player) == 0
                || Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return gOv020_Chain.resolveResult < 0x64 ? 0x64 : 0x63;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
            return 0x7e;
        }
        switch (effect->id) {
        case 0x1339:
        case 0x14dd:
            Ov020_FormatText(text, 0x35, Card_GetName(effect->id));
            break;
        case 0x133a:
        case 0x136a:
            Ov020_FormatText(text, 0x34, Card_GetName(effect->id));
            break;
        }
        Ov020_AskYesNo(text);
        return gOv020_Chain.resolveResult - 1;
    case 0x1a:
    case 0x7e:
        if (data_ov020_0228204c.dialogResult == 0) {
            return gOv020_Chain.resolveResult < 0x64 ? 0x64 : 0x63;
        }
        return 0x7d;
    case 0x7d:
        switch (effect->id) {
        case 0x1339: {
            int side = effect->player;
            int index = Ov020_FindInDeckByName(side, effect->id);
            func_ov020_02241118(side, &gOv020_Duel.players[side & 1].deck[index], 1, 0, 0);
            break;
        }
        case 0x133a: {
            int side = effect->player;
            int index = Ov020_FindInDeckByName(side, effect->id);
            func_ov020_02241118(side, &gOv020_Duel.players[side & 1].deck[index], 0, 1, 0);
            break;
        }
        }
        return 0x1b;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
    case 0x63:
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
