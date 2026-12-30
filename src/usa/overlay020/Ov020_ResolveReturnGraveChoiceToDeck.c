#include "../game/ov020_effect.h"

extern int Ov020_FindInGrave(int player, int copy);
extern void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag);

int Ov020_ResolveReturnGraveChoiceToDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int copy;

    if (effect->choiceCount == 1) {
        copy = effect->targets[0];
        if (Ov020_FindInGrave(effect->player, copy) >= 0) {
            if (effect->id == 0x16d5) {
                Ov020_QueueMoveCopyGraveToDeck(effect->player, copy, 0);
            } else {
                Ov020_QueueMoveCopyGraveToDeck(effect->player, copy, 1);
            }
        }
    }
    return 0;
}
