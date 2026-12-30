#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_piles.h"

extern int func_ov020_021b7c9c(void);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveEmblemOfDragonDestroyer(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 0x15);
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x37);
        return 0x7e;
    case 0x7e:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7d;
    case 0x7d:
        switch (func_ov020_021b7c9c()) {
        case 0xd:
            func_ov020_021d243c(effect->player, Ov020_GetChosenListCard());
            break;
        case 0xe:
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov020_GetChosenListCard());
            break;
        }
        return 0x7c;
    case 0x7c:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
