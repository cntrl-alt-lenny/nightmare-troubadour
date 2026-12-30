#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_piles.h"

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag);

int Ov020_ResolveChooseGraveRecoveryOrReturn(Ov020Effect *effect) {
    int player;
    Ov020CardWord *row;

    if (effect->category != 2) {
        player = effect->player ^ effect->swapPlayer;
        Ov020_QueueAddPlayerEffect(player, effect->id, 1, 0);
        Ov020_ShowPrompt(player, 0x9c);
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        switch (effect->id) {
        case 0x1449:
        case 0x144c:
            Ov020_ShowPrompt(effect->player, 0x4c);
            break;
        case 0x1452:
            Ov020_ShowPrompt(effect->player, 0x4e);
            break;
        case 0x1457:
            Ov020_ShowPrompt(effect->player, 0x4d);
            break;
        }
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        switch (effect->id) {
        case 0x1449:
            row = (Ov020CardWord *)Ov020_GetChosenListCard();
            Ov020_QueueMoveCopyGraveToDeck(effect->player, row->player + ((Ov020CardWord *)Ov020_GetChosenListCard())->index * 2, 1);
            break;
        case 0x144c:
        case 0x1452:
            row = (Ov020CardWord *)Ov020_GetChosenListCard();
            Ov020_QueueMoveCopyGraveToDeck(effect->player, row->player + ((Ov020CardWord *)Ov020_GetChosenListCard())->index * 2, 0);
            break;
        case 0x1457:
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player, (Ov020CardWord *)Ov020_GetChosenListCard());
            break;
        }
        return 0;
    }
    return 0;
}
