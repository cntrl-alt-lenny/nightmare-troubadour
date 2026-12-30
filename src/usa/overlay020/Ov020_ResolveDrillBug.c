#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list.h"

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueWait(int threshold);

int Ov020_ResolveDrillBug(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 13);
            return 0;
        }
        Ov020_QueueDeckShuffle(effect->player);
        Ov020_QueueCommand((effect->player ? 0x8000 : 0) | 0x55, 13,
                gOv020_CardList.cards[0].player + gOv020_CardList.cards[0].index * 2, 0);
        return 0x7f;
    case 0x7f:
        Ov020_QueueFlipDeckTopDisplay(effect->player);
        Ov020_QueueWait(30);
        Ov020_QueueFlipDeckTopDisplay(effect->player);
        return 0;
    }
    return 0;
}
