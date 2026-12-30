#include "../game/ov020_piles.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_player_fields.h"

int Ov020_ResolveExtraDeckChoiceToGraveOrRemove(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_ExtraCounts[effect->player & 1].value == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x1b);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e: {
        int id = Ov020_GetChosenListCard()->id;
        func_ov020_021d9ae8(effect->player, id, 0, 0);
        return 0;
    }
    }
    return 0;
}
