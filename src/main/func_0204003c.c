typedef unsigned char u8;

typedef struct {
    void *buffer;
    int volumeOffset;
} SndStreamChannel;

typedef struct {
    u8 pad0[0x3c];
    int volume;
    u8 pad40[4];
    int channelMask;
    int channelCount;
    u8 channelNo[16];
} SndStrm;

extern SndStreamChannel gNNS_SndStrmChannels[16];
extern unsigned short SND_CalcChannelVolume(int v);
extern void SND_SetChannelVolume(int channels, int volume, int volumeHigh);

void func_0204003c(SndStrm *strm, int volume) {
    int v;
    u8 idx;
    int i;

    strm->volume = volume;
    for (i = 0; i < strm->channelCount; i++) {
        idx = strm->channelNo[i];
        v = SND_CalcChannelVolume(strm->volume + gNNS_SndStrmChannels[idx].volumeOffset);
        SND_SetChannelVolume(1 << idx, v & 0xff, v >> 8);
    }
}
