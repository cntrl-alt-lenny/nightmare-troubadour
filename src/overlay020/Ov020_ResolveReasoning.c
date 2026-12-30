#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountMonstersInDeck(int player);
extern void Ov020_RequestNumber(int player, int effectId, int selection);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueShowTargetAtDeckTop(int player);
extern int Card_IsMonster(int id);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern u32 Card_GetLevel(int id);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202ab44(int id);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveReasoning(Ov020Effect *effect) {
    char message[0x100];
    char number[0x80];
    int player;
    Ov020CardWord *card;
    int owner;
    int id;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
            return 0;
        }
        if (Ov020_CountMonstersInDeck(effect->player) == 0) {
            return 0x64;
        }
        Ov020_RequestNumber(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        gOv020_Chain.resolveValue = data_ov020_02282a4c.unk6c;
        /* A format below 0x10000 is a dialog text number. */
        Ov020_FormatDialogNumber(number, (const char *)0x130, data_ov020_02282a4c.unk6c);
        Ov020_FormatText(message, 0x108, number);
        Ov020_ShowPrompt(effect->player, (int)message);
        return 0x7e;
    case 0x7e:
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        player = effect->player;
        if (gOv020_Duel_DeckCount[player & 1].value != 0) {
            card = gOv020_Duel.players[player & 1].deck;
            id = card->id;
            owner = card->player;
            func_ov020_021ddb08(player, id);
            if (!Ov020_IsCardVisible(player, 0xd, 0)) {
                Ov020_QueueFlipDeckTopDisplay(player);
            }
            Ov020_QueueShowTargetAtDeckTop(player);
            if (!Card_IsMonster(id)) {
                Ov020_SendDeckTopToGrave(player, 1, 0);
                return 0x7d;
            }
            if (gOv020_Chain.resolveValue == Card_GetLevel(id)) {
                Ov020_SendDeckTopToGrave(player, 1, 0);
            } else if (Ov020_CountFreeMonsterZones(effect->player) && Ov020_CanSpecialSummon(effect->player) &&
                       !Card_IsSpecialSummonOnly(id) && func_0202ab44(id)) {
                Ov020_StartSpecialSummonAskPosition(owner, card, 1, 0);
            } else {
                Ov020_SendDeckTopToGrave(player, 1, 0);
            }
        }
        return 0x7c;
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
    }
    return 0;
}
