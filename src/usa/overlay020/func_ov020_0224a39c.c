#include "../game/ov020_effect.h"

extern int Ov020_GetCopyCardId(int idx);
extern int Card_GetAttack(int id);

int func_ov020_0224a39c(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Card_GetAttack(Ov020_GetCopyCardId(effect->eventCopy)) >= 1200;
}
