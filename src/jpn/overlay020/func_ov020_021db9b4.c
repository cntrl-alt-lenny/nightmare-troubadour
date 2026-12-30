#include "../game/ov020_shared.h"
#include "../game/ov020_chain_state.h"

extern Ov020Effect data_ov020_0227def4[];

extern int func_ov020_021dcbc4(void);
extern int func_ov020_021dbb4c(void);
extern int func_ov020_0221d854(void);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

int func_ov020_021db9b4(void) {
    u32 i;
    u32 j;

    if (gOv020_Chain.building != 0) {
        return func_ov020_021dcbc4();
    }
    if (gOv020_Chain.resolving != 0) {
        return func_ov020_021dbb4c();
    }
    if (gOv020_Chain.pendingCount != 0) {
        data_ov020_0227dff4.count = 0;
        for (i = 0; i < gOv020_Chain.pendingCount; i++) {
            Ov020_CopyDuelBytes(&data_ov020_0227def4[i], &gOv020_Chain.pending[i],
                    sizeof(Ov020Effect));
            data_ov020_0227dff4.count++;
            if (data_ov020_0227dff4.count >= 16) {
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
        gOv020_Chain.building = data_ov020_0227dff4.count != 0;
        gOv020_Chain.buildState = 0;
        gOv020_Chain.unk494 = 0;
        return 1;
    }
    if (gOv020_Chain.awaitingReply != 0) {
        if (func_ov020_0221d854() != 0) {
            gOv020_Chain.awaitingReply = 0;
        }
        return 1;
    }
    return 0;
}
