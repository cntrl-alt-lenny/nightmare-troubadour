#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_AiCanEvadeTargetBySetting(Ov020Effect *effect, Ov020Effect *previous) {
    int pair, side, slot;
    int savedC, saved8;
    int result;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount == 1) {
        pair = Ov020_GetTargetSlot(previous, 0);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        if (Ov020_EffectFitsSlot(effect, side, slot) != 0) {
            savedC = Ov020_GetSlot(side, slot)->faceUp;
            saved8 = Ov020_GetSlot(side, slot)->battlePosition;
            Ov020_GetSlot(side, slot)->faceUp = 0;
            Ov020_GetSlot(side, slot)->battlePosition = 1;
            result = Ov020_EffectFitsSlot(previous, side, slot);
            Ov020_GetSlot(side, slot)->faceUp = savedC;
            Ov020_GetSlot(side, slot)->battlePosition = saved8;
            if (result == 0) {
                return 1;
            }
        }
    }
    return 0;
}
