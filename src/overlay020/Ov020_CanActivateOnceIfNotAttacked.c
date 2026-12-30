#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateOnceIfNotAttacked(Ov020Effect *effect, Ov020Effect *previous) {
    if (((func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 21) & 1)
            + ((func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 22) & 1) != 0) {
        return 0;
    }
    return Ov020_CanActivateOncePerTurn(effect, previous);
}
