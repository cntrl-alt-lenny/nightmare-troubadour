#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

extern Unk_02280674 data_ov020_02280674;
extern Ov020Effect data_ov020_02280574[];

extern int func_ov020_021dee48(void);
extern int func_ov020_021dddd0(void);
extern int func_ov020_0221fc2c(void);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

int func_ov020_021ddc38(void) {
    u32 i;
    u32 j;

    if (gOv020_Chain.building != 0) {
        return func_ov020_021dee48();
    }
    if (gOv020_Chain.resolving != 0) {
        return func_ov020_021dddd0();
    }
    if (gOv020_Chain.pendingCount != 0) {
        data_ov020_02280674.unk80 = 0;
        for (i = 0; i < gOv020_Chain.pendingCount; i++) {
            Ov020_CopyDuelBytes(&data_ov020_02280574[i], &gOv020_Chain.pending[i],
                    sizeof(Ov020Effect));
            data_ov020_02280674.unk80++;
            if (data_ov020_02280674.unk80 >= 16) {
                break;
            }
        }
        if (i < gOv020_Chain.pendingCount) {
            for (j = 0; j < gOv020_Chain.pendingCount - i; j++) {
                Ov020_CopyDuelBytes(&gOv020_Chain.pending[j],
                        &gOv020_Chain.pending[i + j], sizeof(Ov020Effect));
            }
        }
        gOv020_Chain.pendingCount -= i;
        gOv020_Chain.building = data_ov020_02280674.unk80 != 0;
        gOv020_Chain.buildState = 0;
        gOv020_Chain.unk494 = 0;
        return 1;
    }
    if (gOv020_Chain.awaitingReply != 0) {
        if (func_ov020_0221fc2c() != 0) {
            gOv020_Chain.awaitingReply = 0;
        }
        return 1;
    }
    return 0;
}
