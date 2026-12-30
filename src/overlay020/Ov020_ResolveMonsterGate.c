#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueShowTargetAtDeckTop(int player);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int func_0202ab44(int id);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void Ov020_EndEventGroup(void);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveMonsterGate(Ov020Effect *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
            return 0;
        }
        return Ov020_CountListableCards(effect->player, effect->id, 0) ? 0x7e : 0x64;
    case 0x7e:
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d: {
        int player = effect->player;
        Ov020CardWord *card;
        int owner;
        int id;

        if (gOv020_Duel_DeckCount[player & 1].value != 0) {
            card = gOv020_Duel.players[player & 1].deck;
            id = card->id;
            owner = card->player;
            func_ov020_021ddb08(player, id);
            if (Ov020_IsCardVisible(player, 0xd, 0) == 0) {
                Ov020_QueueFlipDeckTopDisplay(player);
            }
            Ov020_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0) {
                if (Ov020_CountFreeMonsterZones(effect->player) != 0
                    && Ov020_CanSpecialSummon(effect->player) != 0
                    && func_0202ab44(id) != 0) {
                    Ov020_StartSpecialSummonAskPosition(owner, card, 1, 0);
                } else {
                    Ov020_SendDeckTopToGrave(player, 1, 0);
                }
            } else {
                Ov020_SendDeckTopToGrave(player, 1, 0);
                return 0x7d;
            }
        }
        return 0x7c;
    }
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    case 0x64:
        Ov020_ShowPrompt(effect->player, 0xd);
        return 0x63;
    case 0x63:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x62;
    case 0x62:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
