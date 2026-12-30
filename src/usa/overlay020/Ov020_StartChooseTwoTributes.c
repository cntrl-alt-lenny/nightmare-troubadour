#include "../game/ov020_effect.h"
#include "../game/ov020_request.h"

int Ov020_StartChooseTwoTributes(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_RequestTributeChoice(effect->player, 0xffff, 2);
    return 1;
}
