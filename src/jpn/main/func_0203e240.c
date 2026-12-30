#include <nitro/mi.h>
#include "../game/library_objects.h"

typedef unsigned int u32;
extern void func_020484c8(const void *start, u32 size);
extern void SND_StartTimer(int channels, int capture, int alarms, int commandArg);

void func_0203e240(void) {
    SndCapture *capture = &gNNSi_SndCaptureState;

    if (capture->active == 0) {
        return;
    }
    capture->blockIndex = 0;
    MI_CpuClear32(capture->buffer[0], capture->bufferSize);
    MI_CpuClear32(capture->buffer[1], capture->bufferSize);
    func_020484c8(capture->buffer[0], capture->bufferSize);
    func_020484c8(capture->buffer[1], capture->bufferSize);
    SND_StartTimer(capture->timerChannels, capture->captureMask,
        capture->alarmNo >= 0 ? (1u << capture->alarmNo) : 0, 0);
}
