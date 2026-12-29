#include "game/ov020_effect_steps.h"
#include "game/ov020_request.h"

int Ov020_StartChooseTwoTributes(Ov020Effect *effect) {
    Ov020_RequestTributeChoice(effect->player, 0xffff, 2);
    return 1;
}
