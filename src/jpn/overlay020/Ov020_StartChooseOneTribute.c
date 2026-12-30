#include "../game/ov020_effect.h"

extern void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);

int Ov020_StartChooseOneTribute(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_RequestTributeChoice(effect->player, 0xffff, 1);
    return 1;
}
