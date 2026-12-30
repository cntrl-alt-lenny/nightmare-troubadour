#include "game/ov020_effect.h"

extern void func_ov020_02238e94(int player, int count);

int Ov020_StartChooseTwoRandomHandCards(Ov020Effect *effect) {
    func_ov020_02238e94(effect->player, 2);
    return 1;
}
