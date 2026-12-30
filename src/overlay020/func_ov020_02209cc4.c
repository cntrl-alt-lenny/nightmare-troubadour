#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

/* Empty parameter list: the definition takes only the effect, but this caller keeps r1 intact up to
 * the call, so it passes its second parameter on as well. */
extern int Ov020_CanActivateMiracleDig(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_021d483c(int player, int copy);

int func_ov020_02209cc4(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateMiracleDig(effect, previous) == 0) {
            return 0;
        }
        gOv020_Chain.resolveResult--;
        /* fall through */
    case 0x7f:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x5a);
        return 0x7e;
    case 0x7e:
        Ov020_OpenCardList(effect->player, 9, effect->id, 0);
        return 0x7d;
    case 0x7d:
        for (i = 0; i < 3; i++) {
            Ov020CardWord *card = Ov020_GetListCardByOrder(i + 1);
            func_ov020_021d483c(effect->player, card->player + (card->index << 1));
        }
        return 0;
    }
    return 0;
}
