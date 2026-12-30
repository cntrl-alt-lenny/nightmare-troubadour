#include "../game/pxi_callbacks.h"
#include "../game/power.h"
#include <nitro/shared_work.h>
#include "game/types.h"
#include "../game/power_state.h"
#include <nitro/os_sync.h>

typedef struct {
    u16 unk0;
    void *unk4;
    int unk8;
} UnkStruct_020490a0;

extern u16 data_021b2d04;
extern UnkStruct_020490a0 data_021b2d2c;

extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void func_02050230(int unused, void *payload, int error);

void func_0205031c(void) {
    int i;

    if (data_021b2d04 != 0) {
        return;
    }
    data_021b2d04 = 1;
    gPmiWork.busy = 0;
    gPmiWork.callback = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, func_02050230);
    for (i = 0; i < 4; i++) {
        gPMi_RegisterReadRequests[i].ready = 0;
    }
    OS_InitMutex(&data_021b2d2c);
    gPmLcdOffFrame = SHARED_FRAME_COUNT;
}
