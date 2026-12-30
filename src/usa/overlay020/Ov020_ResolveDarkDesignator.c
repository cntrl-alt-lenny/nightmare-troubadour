#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_chain_state.h"
#include "game/ov020_choice_ids.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_request.h"

typedef unsigned short u16;

int Ov020_ResolveDarkDesignator(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    int index;
    int id = self->targets[0];
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        index = Ov020_FindInDeckByName(1 - self->player, id);
        if (index < 0) {
            Ov020_ShowPrompt(self->player, MSG_NO_DECK_TARGET);
            return 0x78;
        }
        func_ov020_021d2604(1 - self->player,
                &gOv020_Duel.players[(1 - self->player) & 1].deck[index]);
        return 0x64;
    case 0x78:
        Ov020_RequestShowOtherDeck(self->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(1 - self->player);
        return 0;
    }
    return 0;
}
