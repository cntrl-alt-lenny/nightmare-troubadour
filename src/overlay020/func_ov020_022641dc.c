typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int unk18_14 : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    int mode;
    int unk4;
    int step;
} Ov020Banner;

typedef struct {
    char pad0[0xa4];
    int unkA4;
    int unkA8;
    int unkAC;
} Unk_02282ac8;

struct SoundEntry;

extern Unk_02282ac8 data_ov020_02282ac8;
extern const char *data_ov020_0227ed48[];
extern const char data_ov020_0227ed60[];
extern const char data_ov020_0227ed78[];
extern const char data_ov020_0227ed90[];
extern void func_ov020_02265370(Ov020Banner *banner);
extern void func_ov020_02264c24(Ov020Banner *banner);
extern void func_ov020_02264694(Ov020Banner *banner);
extern void Ov020_SetCardTextView(int view);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov020_022641dc(Ov020Banner *banner, int mode, int index) {
    banner->mode = mode;
    banner->unk4 = index;
    banner->step = 0;
    switch (mode) {
    case 1:
        func_ov020_02265370(banner);
        return;
    case 2:
        func_ov020_02264c24(banner);
        return;
    case 3:
        func_ov020_02264694(banner);
        return;
    case 4: {
        char path[32];
        GraphicsLoadRequest load;
        void *file;

        if (data_ov020_02282ac8.unkA4 != 0) {
            Ov020_SetCardTextView(0);
        }
        OS_SPrintf(path, data_ov020_0227ed60, data_ov020_0227ed48[index]);
        file = func_02006d98(path, 4);
        func_0201bafc(&load);
        load.file = file;
        load.layer = 9;
        load.tileOffset = 0x9f00;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
        OS_SPrintf(path, data_ov020_0227ed78, data_ov020_0227ed48[index]);
        file = func_02006d98(path, 4);
        func_0201bafc(&load);
        load.file = file;
        load.layer = 4;
        load.tileOffset = 0x5080;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
        return;
    }
    case 5: {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov020_0227ed90, 4);
        load.layer = 9;
        load.tileOffset = 0x8f00;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
        Sound_PlayEffect(0x61, -1, 0, 1);
        return;
    }
    }
}
