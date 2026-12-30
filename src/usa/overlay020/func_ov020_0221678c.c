#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_fusion_rules.h"

extern int Card_GetFrame(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_02216d08(int fusionId);
extern void func_ov020_02216cb0(void);
extern void func_ov020_02216bec(int card);
extern int func_0202a208(int id);

int func_ov020_0221678c(int player, int fusionId) {
    Ov020CardWord *card;
    int i;

    if (Card_GetFrame(fusionId) != 2) {
        return 0;
    }
    if (Ov020_IsCardProhibited(fusionId, -1) != 0) {
        return 0;
    }
    gOv020_Chain.fusionId = fusionId;
    gOv020_Chain.required = func_ov020_02216d08(fusionId);
    gOv020_Chain.index = 0;
    gOv020_Chain.blockSubstitutes = 0;
    if (gOv020_Chain.required == 0) {
        return 0;
    }
    func_ov020_02216cb0();
    for (i = 0; i < gOv020_Chain.required; i++) {
        card = Ov020_FindHandOrFieldFusionMaterial(player);
        if (card == 0) {
            return 0;
        }
        gOv020_Chain.chosenCopies[gOv020_Chain.index++] = card->player + card->index * 2;
        func_ov020_02216bec(card->id);
        if (func_0202a208(card->id) != 0) {
            gOv020_Chain.blockSubstitutes = 1;
        }
    }
    return 1;
}
