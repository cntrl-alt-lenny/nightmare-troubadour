#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_FindInDeckByName(int player, int cardId);
extern int func_ov020_021d2604(int player, Ov020CardWord *card);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSearchDeckForMoreCopies(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = 2;
        return 0x7f;
    case 0x7f: {
        int idx = Ov020_FindInDeckByName(effect->player, effect->id);
        if (idx >= 0) {
            int player = effect->player;
            if (func_ov020_021d2604(player, &gOv020_Duel.players[player & 1].deck[idx])) {
                gOv020_Chain.resolveValue--;
                return gOv020_Chain.resolveValue > 0 ? 0x7e : 0x64;
            }
        }
        return 0x6f;
    }
    case 0x7e:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) <= 0) {
            return 0x64;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227fc6c.dialogResult = 1;
            return 0x7d;
        }
        Ov020_FormatText(text, 0x1c, Card_GetName(0x114f));
        Ov020_AskYesNo(Ov020_TextMessage(text));
        return 0x7d;
    case 0x7d:
        return data_ov020_0227fc6c.dialogResult != 0 ? 0x7f : 0x64;
    case 0x6f:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0xa;
    }
    return 0;
}
