#include "../game/ov020_effect.h"

extern int Ov020_GetCopyCardId(int idx);
extern int Card_IsToken(int id);

int Ov020_CanActivateTokenFeastevil(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event != 8) {
        return 0;
    }
    return Card_IsToken(Ov020_GetCopyCardId(effect->eventCopy));
}
