#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_request_values.h"

extern int Ov020_CanActivateWithFiveListableCards(Ov020Effect *self, Ov020Effect *unused1);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern void Ov020_QueueReorderDeckCardFromList(int player);
extern void func_ov020_022368ac(int player, int effectId, const u16 *cards, int count);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int func_ov020_021d243c(int player, Ov020CardWord *card);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolvePainfulChoice(Ov020Effect *effect, Ov020Effect *previous) {
    char text[0x100];
    u16 cards[5];
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (!Ov020_CanActivateWithFiveListableCards(effect, previous)) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x2b);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 0xb, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov020_QueueReorderDeckCardFromList(effect->player);
        return 0x7d;
    case 0x7d:
        for (i = 0; i < 5; i++) {
            cards[i] = gOv020_Duel.players[effect->player & 1].deck[i].id;
        }
        func_ov020_022368ac(1 - effect->player, effect->id, cards, 5);
        return 0x7c;
    case 0x7c:
        Ov020_FormatText(text, 0x108, Card_GetName(data_ov020_022803cc.replyValues[0]));
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(text));
        return 0x7b;
    case 0x7b:
        func_ov020_021d243c(effect->player, Ov020_GetCardWordByCopy(data_ov020_022803cc.replyValues[1]));
        return 0x7a;
    case 0x7a:
        Ov020_SendDeckTopToGrave(effect->player, 4, 0);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0x63;
    }
    return 0;
}
