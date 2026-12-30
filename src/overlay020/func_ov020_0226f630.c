typedef unsigned int u32;

typedef struct SoundEntry SoundEntry;

typedef struct {
    char pad0[0xbbc];
    int mode;
    int argument;
    int unkBC4;
    int step;
    int timer;
    char padBD0[0x54];
    int recovery;
    char padC28[0x10];
    int unkC38;
    int unkC3C;
} Ov020Animation;

extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

int func_ov020_0226f630(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        Sound_PlayEffect(0x33, -1, 0, 1);
        self->unkC3C = self->argument;
        self->unkC38 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer <= 8) {
            self->unkC38 = (self->timer << 8) / 8;
        } else {
            self->unkC38 = ((0x10 - self->timer) << 8) / 8;
        }
        if (self->timer >= 0x10) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2:
        self->unkC38 = 0;
        self->recovery = 0xc;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
