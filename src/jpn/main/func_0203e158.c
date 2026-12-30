#include "../game/library_objects.h"
typedef unsigned char u8;

extern int NNS_SndLockChannel(int mask);

int func_0203e158(SndStrm *stream, int count, const u8 *channels) {
    int mask = 0;
    int i;

    for (i = 0; i < count; i++) {
        stream->channelNo[i] = channels[i];
        mask |= 1 << channels[i];
    }
    if (NNS_SndLockChannel(mask) == 0) {
        return 0;
    }
    stream->channelCount = count;
    stream->channelMask = mask;
    return 1;
}
