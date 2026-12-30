#include <nitro/shared_work.h>
#include "game/types.h"
#include <nitro/os_sync.h>

typedef struct {
    u16 unk0;
    void *unk4;
    int unk8;
} UnkStruct_020490a0;

typedef struct {
    u16 ready;
    u16 *value;
} PMiRegisterReadRequest;

typedef struct {
    int busy;
    void *callback;
    int unk8;
    int *ledPattern;
} PMiWork;

extern u16 data_021b4da4;
extern PMiWork gPmiWork;
extern PMiRegisterReadRequest gPMi_RegisterReadRequests[];
extern UnkStruct_020490a0 data_021b4dcc;
extern int gPmLcdOffFrame;

extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void func_02050ebc(int unused, unsigned int word, int error);

void func_02050fa8(void) {
    int i;

    if (data_021b4da4 != 0) {
        return;
    }
    data_021b4da4 = 1;
    gPmiWork.busy = 0;
    gPmiWork.callback = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, func_02050ebc);
    for (i = 0; i < 4; i++) {
        gPMi_RegisterReadRequests[i].ready = 0;
    }
    OS_InitMutex(&data_021b4dcc);
    gPmLcdOffFrame = SHARED_FRAME_COUNT;
}
