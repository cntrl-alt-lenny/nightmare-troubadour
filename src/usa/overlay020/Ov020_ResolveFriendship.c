#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021c3e50(int player, u32 cardId);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern void Ov020_QueueSetLifePoints(int player, int lifePoints);

int Ov020_ResolveFriendship(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];
    int handIndex;
    int lifePoints;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (data_ov020_0228066c.replyValues[0] != 0) {
            return 0x78;
        }
        Ov020_QueueCommand((u16)((effect->player ? 0x8000 : 0) | 0x5c), 0, 0, 0);
        return 0x7e;
    case 0x7e:
        if (func_ov020_021c3e50(effect->player, 0x167b) >= 0) {
            Ov020_FormatText(text, 0x12b, Card_GetName(0x167b));
            Ov020_AskYesNo(Ov020_TextMessage(text));
            return 0x7d;
        }
        Ov020_ShowPrompt(effect->player, 0x12c);
        return 0;
    case 0x7d:
        if (data_ov020_0227fc6c.dialogResult == 0) {
            return 0;
        }
        handIndex = func_ov020_021c3e50(effect->player, 0x167b);
        Ov020_QueueShowHandCard(effect->player,
                gOv020_Duel.players[effect->player & 1].hand[handIndex].index * 2
                        + gOv020_Duel.players[effect->player & 1].hand[handIndex].player);
        return 0x78;
    case 0x78:
        Ov020_QueueCommand((u16)((effect->player ? 0x8000 : 0) | 0x5c), 1, 0, 0);
        lifePoints = (gOv020_Duel.players[0].lifePoints + gOv020_Duel.players[1].lifePoints + 1) >> 1;
        Ov020_QueueSetLifePoints(1 - effect->player, lifePoints);
        Ov020_QueueSetLifePoints(effect->player, lifePoints);
        return 0;
    }
    return 0;
}
