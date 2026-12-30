#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);
extern int func_ov020_021c7cc4(int player, int cardId);

int func_ov020_0220c33c(int player, int area, int index) {
    Ov020Effect *effect = gOv020_Chain.effect;
    int id;
    int fits;

    if (player == effect->player && area == 0xb) {
        id = gOv020_Duel.players[player & 1].hand[index].id;
        fits = 0;
        switch (effect->choiceCount) {
        case 0:
            if (Card_IsMonster(id) && func_ov020_021c7cc4(player, (u16)id)) {
                fits = 1;
            } else {
                fits = 0;
            }
            break;
        case 1:
            fits = Card_IsMonster(id) == 0;
            break;
        case 2:
            if (Card_IsMonster(id) == 0 && index != gOv020_Chain.effect->targets[1]) {
                fits = 1;
            } else {
                fits = 0;
            }
            break;
        }
        if (fits) {
            return 0x800;
        }
    }
    return 0;
}
