typedef struct {
    int unk0;
    int unk4;
    short unk8;
    unsigned short unka;
} SoundRamp;

typedef struct {
    char pad0[0x88];
    SoundRamp unk88;
    SoundRamp unk94;
} SoundWithRamps;

extern void func_0203177c(SoundRamp *ramp, int target, int frames);

void func_0203176c(SoundWithRamps *sound, int target, int frames) {
    func_0203177c(&sound->unk94, target, frames);
}
