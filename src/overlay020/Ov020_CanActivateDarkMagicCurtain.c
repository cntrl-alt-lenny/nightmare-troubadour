#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020PlayerCount data_ov020_0228105c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect,
                                                      Ov020Effect *unusedContext);

int Ov020_CanActivateDarkMagicCurtain(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if ((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 16) & 1) {
        return 0;
    }
    return data_ov020_0228105c[effect->player & 1].count != 0;
}
