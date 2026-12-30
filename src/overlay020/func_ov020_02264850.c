typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BG3CNT_SUB (*(volatile u16 *)0x0400100e)
#define REG_BLDCNT_SUB (*(volatile u16 *)0x04001050)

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
    int unkC;
} Ov020Banner;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

struct Mtx22 {
    int m[4];
};

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct OamManager OamManager;
typedef struct Unk_02282ec4 Unk_02282ec4;

extern Struct_02096fa8 data_02096fa8;
extern u32 data_ov020_02282b5c[];
extern const char data_ov020_0227edc8[];
extern OamManager gOv020_BoardOamManager;
extern Unk_02282ec4 data_ov020_02282ec4;

extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void func_020420c8(int *matrix, int x, int y);
extern void G2x_SetBGyAffine_(void *reg, const struct Mtx22 *mtx, int centerX, int centerY, int scrollX, int scrollY);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern void func_ov020_0226578c(void *arg0, int index);

static inline void setPosition(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov020_02264850(Ov020Banner *banner) {
    int x;
    int y;
    struct Mtx22 m;

    x = data_02096fa8.unk4_3 ? -24 : 24;
    y = 72;
    if (banner->step < 8) {
        int scale;
        int weight;
        u32 planes;

        banner->step++;
        scale = 0x1000 - ((8 - banner->step) << 10) / 8;
        weight = banner->step * 2;
        G2x_SetBlendAlpha_(&REG_BLDCNT_SUB, 8, 63, weight, 16 - weight);
        planes = (REG_DISPCNT_SUB & 0x1f00) >> 8;
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | ((planes | 8) << 8);
        banner->unkC = 0;
        func_020420c8(m.m, scale, scale);
        G2x_SetBGyAffine_(data_ov020_02282b5c, &m, 128, 16, -x, -y);
    } else if (banner->step == 8) {
        int frame;
        int i;
        Sprite sprite;

        if (banner->unkC == 0) {
            func_020420c8(m.m, 0x1000, 0x1000);
            G2x_SetBGyAffine_(data_ov020_02282b5c, &m, 128, 16, -x, -y);
        }
        banner->unkC++;
        banner->step += banner->unkC >= (banner->unk4 == 3 ? 36 : 16);
        REG_BLDCNT_SUB = 0;
        frame = banner->unkC / 6 + 1;
        if (banner->unk4 != 3 || frame > 5) {
            REG_BG3CNT_SUB &= ~3;
            return;
        }
        REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~3) | 3;
        if (banner->unkC % 6 == 1) {
            char path[0x20];
            GraphicsLoadRequest load;
            void *file;

            OS_SPrintf(path, data_ov020_0227edc8, frame);
            file = func_02006d98(path, 4);
            func_0201bafc(&load);
            load.file = file;
            load.layer = 9;
            load.tileOffset = 0x8f00;
            load.paletteOffset = 0x100;
            GraphicsLoad_Run(&load);
            func_02006d70(file);
        }
        sprite.attr = 0x80000000;
        sprite.tile = 0x8000;
        for (i = 0; i < 5; i++) {
            setPosition(&sprite, x + 110 + (i - 2) * 32, y);
            sprite.tile = (sprite.tile & ~0x3ff) | ((0x8f00 + i * 0x200) / 128);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
    } else if (banner->step < 16) {
        int scale;

        banner->step++;
        scale = 0x1000 + ((banner->step - 8) << 12) / 8;
        REG_BLDCNT_SUB = 0;
        REG_BG3CNT_SUB &= ~3;
        func_020420c8(m.m, scale, scale);
        G2x_SetBGyAffine_(data_ov020_02282b5c, &m, 128, 16, -x, -y);
    } else {
        u32 planes = (REG_DISPCNT_SUB & 0x1f00) >> 8;

        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | ((planes & ~8) << 8);
        REG_BLDCNT_SUB = 0;
        func_ov020_0226578c(&data_ov020_02282ec4, banner->unk4);
        banner->mode = 0;
    }
}
