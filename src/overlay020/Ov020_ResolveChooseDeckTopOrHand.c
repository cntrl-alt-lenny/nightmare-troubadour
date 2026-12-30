#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_e : 8;
    u32 index : 7;
    u32 unk0_1d : 3;
} Ov020CardWordView;

extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern int Ov020_CountFaceUpCards(int cardId);
extern int Ov020_AskYesNo(int text);
extern int func_ov020_021d46c0(int player, Ov020CardWordView *card);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueWait(int threshold);
extern void Ov020_RequestShowOtherDeck(int player);

int Ov020_ResolveChooseDeckTopOrHand(Ov020Effect *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0x78;
        }
        Ov020_ShowPrompt(effect->player, 0x5e);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, ((Ov020CardWordView *)Ov020_GetChosenListCard())->id);
        return 0x7d;
    case 0x7d:
        if (Ov020_CountFaceUpCards(0x159d) != 0) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_AskYesNo(0x131);
            }
        } else {
            data_ov020_0228204c.dialogResult = 0;
        }
        return 0x7c;
    case 0x7c:
        if (data_ov020_0228204c.dialogResult != 0) {
            func_ov020_021d46c0(effect->player, (Ov020CardWordView *)Ov020_GetChosenListCard());
        } else {
            int playerBit;
            Ov020CardWordView *card;

            Ov020_QueueDeckShuffle(effect->player);
            playerBit = effect->player ? 0x8000 : 0;
            card = (Ov020CardWordView *)Ov020_GetChosenListCard();
            Ov020_QueueCommand(playerBit | 0x55, 0xd, ((Ov020CardWordView *)Ov020_GetChosenListCard())->index * 2 + card->player, 0);
            Ov020_QueueFlipDeckTopDisplay(effect->player);
            Ov020_QueueWait(0x1e);
            Ov020_QueueFlipDeckTopDisplay(effect->player);
            return 0;
        }
        return 0x64;
    case 0x78:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 1;
    }
    return 0;
}
