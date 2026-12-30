typedef unsigned char u8;

typedef struct {
    u8 pad0[0x3c];
    int volume;
    u8 pad40[4];
    int channelMask;
    int channelCount;
    u8 channelNo[16];
} SndStrm;

typedef struct {
    SndStrm strm;
    u8 pad5C[0xc0];
    int channelRefs;
} SndArcStrmPlayer;

extern void NNS_SndStrmFreeChannel(SndStrm *stream);

void func_02041d20(SndArcStrmPlayer *player) {
    if (player->channelRefs == 0) {
        return;
    }
    player->channelRefs--;
    if (player->channelRefs != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&player->strm);
}
