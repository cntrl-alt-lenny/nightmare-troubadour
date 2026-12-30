#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern Ov020EffectChain data_ov020_02280674;
extern Ov020QueuedEffect data_ov020_02280574[];

extern int func_ov020_021dee48(void);
extern int func_ov020_021dddd0(void);
extern int func_ov020_0221fc2c(void);
extern void Ov020_CopyDuelBytes(void *destination, const void *source, int size);

int func_ov020_021ddc38(void) {
    u32 i;
    u32 j;

    if (data_ov020_02280274.unk48C != 0) {
        return func_ov020_021dee48();
    }
    if (data_ov020_02280274.unk498 != 0) {
        return func_ov020_021dddd0();
    }
    if (data_ov020_02280274.pendingCount != 0) {
        data_ov020_02280674.count = 0;
        for (i = 0; i < data_ov020_02280274.pendingCount; i++) {
            Ov020_CopyDuelBytes(&data_ov020_02280574[i], &data_ov020_02280274.pending[i],
                    sizeof(Ov020QueuedEffect));
            data_ov020_02280674.count++;
            if (data_ov020_02280674.count >= 16) {
                break;
            }
        }
        if (i < data_ov020_02280274.pendingCount) {
            for (j = 0; j < data_ov020_02280274.pendingCount - i; j++) {
                Ov020_CopyDuelBytes(&data_ov020_02280274.pending[j],
                        &data_ov020_02280274.pending[i + j], sizeof(Ov020QueuedEffect));
            }
        }
        data_ov020_02280274.pendingCount -= i;
        data_ov020_02280274.unk48C = data_ov020_02280674.count != 0;
        data_ov020_02280274.unk490 = 0;
        data_ov020_02280274.unk494 = 0;
        return 1;
    }
    if (data_ov020_02280274.unk57C != 0) {
        if (func_ov020_0221fc2c() != 0) {
            data_ov020_02280274.unk57C = 0;
        }
        return 1;
    }
    return 0;
}
