typedef struct {
    int unk0;
    int unk4;
    short unk8;
    unsigned short unka;
} SoundRamp;

extern int Div(int num, int denom);

void func_0203177c(SoundRamp *ramp, int target, int frames) {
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
