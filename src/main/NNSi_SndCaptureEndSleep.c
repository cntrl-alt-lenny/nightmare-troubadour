#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct {
    int active;
    char pad4[8];
    void *buffer[2];
    u32 bufferSize;
    char pad18[4];
    int blockIndex;
    char pad20[4];
    int timerChannels;
    int captureMask;
    int alarmNo;
} SndCapture;

extern SndCapture gNNSi_SndCaptureState;
extern void DC_FlushRange(const void *start, u32 size);
extern void SND_StartTimer(int channels, int capture, int alarms, int commandArg);

void NNSi_SndCaptureEndSleep(void) {
    SndCapture *capture = &gNNSi_SndCaptureState;

    if (capture->active == 0) {
        return;
    }
    capture->blockIndex = 0;
    MI_CpuClear32(capture->buffer[0], capture->bufferSize);
    MI_CpuClear32(capture->buffer[1], capture->bufferSize);
    DC_FlushRange(capture->buffer[0], capture->bufferSize);
    DC_FlushRange(capture->buffer[1], capture->bufferSize);
    SND_StartTimer(capture->timerChannels, capture->captureMask,
        capture->alarmNo >= 0 ? (1u << capture->alarmNo) : 0, 0);
}
