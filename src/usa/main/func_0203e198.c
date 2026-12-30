typedef unsigned char u8;

typedef struct {
    u8 pad0[0x3c];
    int volume;
    u8 pad40[4];
    int channelMask;
    int channelCount;
    u8 channelNo[16];
} SndStrm;

extern int NNS_SndLockChannel(int mask);

int func_0203e198(SndStrm *stream, int count, const u8 *channels) {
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
