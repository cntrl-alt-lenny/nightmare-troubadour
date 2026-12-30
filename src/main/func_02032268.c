typedef struct {
    char pad0[0x70];
} SndStrm;

typedef struct {
    int unk0;
    SndStrm unk4;
    char pad74[0x3a];
    unsigned char unkae[2];
} StreamPlayer;

extern signed char data_021acfc0[];
extern void NNS_SndStrmFreeChannel(SndStrm *stream);

void func_02032268(StreamPlayer *player) {
    int channel;

    NNS_SndStrmFreeChannel(&player->unk4);
    channel = player->unkae[0];
    if (channel < 0xff) {
        data_021acfc0[channel] = 0;
    }
    channel = player->unkae[1];
    if (channel < 0xff) {
        data_021acfc0[channel] = 0;
    }
}
