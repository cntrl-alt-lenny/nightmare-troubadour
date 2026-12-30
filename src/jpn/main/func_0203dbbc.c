typedef struct SndSeqPlayer SndSeqPlayer;

typedef struct {
    SndSeqPlayer *player;
} SndHandle;

extern void NNSi_SndPlayerStopSeq(SndSeqPlayer *player, int frames);

void func_0203dbbc(SndHandle *handle, int frames) {
    NNSi_SndPlayerStopSeq(handle->player, frames);
}
