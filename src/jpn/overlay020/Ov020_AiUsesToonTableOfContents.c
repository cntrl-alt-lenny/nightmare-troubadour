#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_02242430(int player, int id);
extern int func_0202a434(int id);

int Ov020_AiUsesToonTableOfContents(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    if (func_ov020_02242430(effect->player, 0x12be) != 0) {
        return 1;
    }
    if (func_ov020_02242430(effect->player, 0xfbb) != 0) {
        return 1;
    }
    for (i = 0; i <= 10; i++) {
        if (Ov020_GetSlot(effect->player, i)->card.id != 0 &&
                Ov020_GetSlot(effect->player, i)->faceUp != 0) {
            if (func_0202a434(Ov020_GetSlot(effect->player, i)->card.id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
