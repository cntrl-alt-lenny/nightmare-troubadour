#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource, u16 kindAndParameter, u16 value);

int Ov020_ResolveRiryoku(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int first, second;
    int firstPlayer, firstSlot, secondPlayer, secondSlot, half;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &first) != 0
            && Ov020_IsTargetStillThere(effect, 1, &second) != 0) {
        firstPlayer = first & 0xff;
        firstSlot = ((u16)first >> 8) & 0xff;
        secondPlayer = second & 0xff;
        secondSlot = ((u16)second >> 8) & 0xff;
        half = (Ov020_GetSlotAttack(firstPlayer, firstSlot) + 1) >> 1;
        if (Ov020_GetSlot(firstPlayer, firstSlot)->faceUp == 0) {
            return 0;
        }
        if (Ov020_GetSlot(secondPlayer, secondSlot)->faceUp == 0) {
            return 0;
        }
        half = half / 10 * 2;
        Ov020_TryAddSlotEffect(effect, firstPlayer, firstSlot, effect->id, 2, half);
        Ov020_TryAddSlotEffect(effect, secondPlayer, secondSlot, effect->id, 2, half + 1);
    }
    return 0;
}
