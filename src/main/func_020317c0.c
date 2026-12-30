typedef struct {
    int unk0;
    int unk4;
    short unk8;
    unsigned short unka;
} SoundRamp;

typedef struct {
    char pad0[0xa0];
    SoundRamp unka0;
} StreamPlayer;

extern int Div(int num, int denom);

void func_020317c0(StreamPlayer *player, int target, int frames) {
    SoundRamp *ramp = &player->unka0;
    int value = target << 8;
    int step;

    ramp->unk4 = value;
    ramp->unka = frames;
    if (frames == 0) {
        return;
    }
    step = Div(value - ramp->unk0, frames);
    if (step == 0) {
        step = 1;
    }
    ramp->unk8 = step;
}
