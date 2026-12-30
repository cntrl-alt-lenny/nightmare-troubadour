typedef struct {
    unsigned char pad0[0x10c];
    unsigned int active : 1;
    unsigned int playing : 1;
    unsigned int startRequested : 1;
    unsigned char pad110[0x38];
    int *unk148;
} SndArcStrmPlayer;

void func_02041e78(SndArcStrmPlayer *self) {
    if (self->unk148 != 0) {
        *self->unk148 = 0;
        self->unk148 = 0;
    }
    self->active = 0;
    self->startRequested = 0;
    self->playing = 0;
}
