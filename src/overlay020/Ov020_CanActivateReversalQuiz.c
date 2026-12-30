#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_0228105c[];
extern int Ov020_CountHandExceptSource(Ov020Effect *effect, int player);
extern int func_ov020_021c3eac(int player);
extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateReversalQuiz(Ov020Effect *effect) {
    if (data_ov020_0228105c[effect->player & 1].count == 0) {
        return 0;
    }
    if (Ov020_CountHandExceptSource(effect, effect->player) != 0 ||
            func_ov020_021c3eac(effect->player) != 0) {
        if (Ov020_CountActiveCards(0x1332) > 0) {
            return 0;
        }
    }
    return 1;
}
