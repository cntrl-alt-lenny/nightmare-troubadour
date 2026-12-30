#include "game/ov020_prompt.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

extern int Ov020_FindInDeckByName(int player, int cardId);
extern int func_ov020_021d46c0(int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSearchPolymerization(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int index;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        index = Ov020_FindInDeckByName(effect->player, 0x12e5);
        if (index < 0 || !func_ov020_021d46c0(effect->player,
                &gOv020_Duel.players[effect->player & 1].deck[index])) {
            Ov020_ShowPrompt(effect->player, 0x15);
        }
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 1;
    }
    return 0;
}
