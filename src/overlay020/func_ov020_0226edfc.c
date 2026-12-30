typedef struct {
    char pad0[0xbb8];
    int unkBB8;
    int mode;
    int argument;
    int unkBC4;
    int step;
    int timer;
    char padBD0[0x54];
    int recovery;
} Ov020Animation;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

typedef struct {
    int script;
    int effectId;
} Ov020SpriteEffect;

extern Unk_02283560 data_ov020_02283560;
extern Ov020SpriteEffect data_ov020_02284280[16];
extern void *func_ov020_022761e8(Ov020SpriteEffect *effects, int effectId, int flags, void *a, int b);
extern void func_ov020_0226e05c(Unk_02283560 *status);
extern void func_0202d7fc(int a, int b, int c, int d);

int func_ov020_0226edfc(Ov020Animation *self) {
    switch (self->step) {
    case 0:
        self->unkBB8 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer == 0x28) {
            int result = self->argument;
            Ov020SpriteEffect *effects = data_ov020_02284280;

            func_ov020_022761e8(effects, 0x27, result == 1 ? 0 : result == 2 ? 1 : 2, 0, 0);
            func_0202d7fc(result == 1 ? 0x29 : result == 2 ? 0x2a : 0x2b, 1, 0, -1);
        }
        if (self->timer >= 0x10e) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2:
        func_ov020_0226e05c(&data_ov020_02283560);
        self->recovery = 0xc;
        self->mode = 0;
        return 0;
    }
    self->timer++;
    return 1;
}
