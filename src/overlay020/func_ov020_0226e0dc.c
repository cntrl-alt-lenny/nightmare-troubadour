typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *file;
    char pad4[8];
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 unk14_4 : 12;
    char pad16[0xe];
} GraphicsLoadRequest;

typedef struct {
    char pad0[0x3c];
    int remaining[2];
    int change[2];
    int changeTimer;
    int changeMode;
} Ov020StatusPanel;

typedef struct SoundEntry SoundEntry;

extern const char data_ov020_0227f414[];
extern const char data_ov020_0227f42c[];

extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0226e0dc(Ov020StatusPanel *self, int side, int delta, int mode) {
    GraphicsLoadRequest load;

    if (delta == 0) {
        return;
    }
    self->change[side] = delta;
    self->changeMode = mode;
    self->changeTimer = 0x100;
    if (mode != 4) {
        self->remaining[side] = delta;
    }
    if (mode != 5) {
        void *file;
        const char *path;

        if (mode == 0) {
            path = data_ov020_0227f414;
        } else {
            path = data_ov020_0227f42c;
        }
        file = func_02006d98(path, 4);
        func_0201bafc(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x5080;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    switch (self->changeMode) {
    case 1:
    case 2:
        Sound_PlayEffect(0x39, -1, 0, 1);
        return;
    case 3:
        Sound_PlayEffect(0x4f, -1, 0, 1);
        return;
    case 0:
        Sound_PlayEffect(0x40, -1, 0, 1);
        return;
    }
}
