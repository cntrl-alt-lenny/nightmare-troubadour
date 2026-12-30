#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int a, int b);

/* context is unused here, but func_ov020_02254480 passes it on. */
int func_ov020_022544b4(Ov020_022544b4 *effect, Ov020_022544b4 *context) {
    return func_ov020_021ca8b8(effect->player, 10)->unk0 == 0;
}
