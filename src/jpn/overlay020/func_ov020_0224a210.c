#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Card_GetFlipKind(int id);
extern int func_ov020_021c05a8(int player, int slot);

int func_ov020_0224a210(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i <= 4; i++) {
        if (Card_GetFlipKind(Ov020_GetSlot(effect->player, i)->card.id) != 0 &&
                Ov020_GetSlot(effect->player, i)->faceUp != 0) {
            if (data_ov020_0227f9cc.turnPlayer != effect->player ||
                    func_ov020_021c05a8(effect->player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
