typedef short s16;

typedef struct SoundRamp {
    int current;
    int target;
    s16 step;
    s16 frames;
} SoundRamp;

void func_0202cae4(SoundRamp *ramp, int value) {
    ramp->target = value << 8;
    ramp->current = ramp->target;
    ramp->frames = 0;
    ramp->step = 0;
}
