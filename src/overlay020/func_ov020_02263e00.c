typedef unsigned short u16;
typedef unsigned int u32;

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

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct OamManager OamManager;

extern const short gSinCosTable[];
extern Struct_02096fa8 data_02096fa8;
extern OamManager gOv020_BoardOamManager;
extern OamManager data_ov020_02282b14;

extern void func_ov020_02264dd0(Ov020Banner *banner);
extern void func_ov020_02264850(Ov020Banner *banner);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern int NNS_G2dEntryOamManagerAffine(OamManager *s, int *values);
extern void func_020420c8(int *matrix, int x, int y);

static inline void setPosition(Sprite *sprite, int y, int x) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void setTile(Sprite *sprite, int tile) {
    sprite->tile = (sprite->tile & ~0x3ff) | tile;
}

static inline void place(Sprite *sprite, int x, int y, int tile) {
    setPosition(sprite, y, x);
    setTile(sprite, tile);
}

void func_ov020_02263e00(Ov020Banner *banner) {
    switch (banner->mode) {
    case 1:
        func_ov020_02264dd0(banner);
        return;
    case 2:
        if (banner->unk4 != 3) {
            return;
        }
        func_ov020_02264850(banner);
        return;
    case 4: {
        Sprite sprite;
        int angle = banner->step;
        int y;

        if (angle >= 32) {
            angle = 32;
        }
        angle = (angle << 10) >> 4;
        y = gSinCosTable[angle * 2 + 1];
        sprite.attr = 0xc0002000;
        sprite.tile = 0x153e;
        y = ((y << 7) >> 12) - 32;
        if (y - 40 > -64) {
            int x = data_02096fa8.unk4_3 ? -24 : 24;

            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y - 40) & 0xff) | (((x + 96) & 0x1ff) << 16);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        } else {
            place(&sprite, 96, y + 224, 0x284);
            sprite.attr &= ~0xc00;
            sprite.tile &= ~0xf000;
            NNS_G2dEntryOamManagerOam(&data_ov020_02282b14, &sprite, 1);
        }
        if (banner->step >= 48) {
            banner->mode = 0;
        }
        return;
    }
    case 5: {
        Sprite sprite;
        int frame = (banner->step / 4) % 4;
        int width = 32;
        int half;

        switch (data_02096fa8.unk4_0) {
        case 4:
        case 5:
            frame = (banner->step / 4) % 2;
            width = 64;
            break;
        }
        sprite.attr = (width == 32 ? 0xc0004000 : 0xc0000000) | 0x2000;
        sprite.tile = 0x1000;
        if (banner->step < 16) {
            int matrix[4];

            func_020420c8(matrix, 0x1000, 0x10000 / (banner->step + 1));
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 |
                (NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix) << 25);
        } else if (banner->step > 80) {
            int matrix[4];

            func_020420c8(matrix, 0x1000, 0x10000 / (97 - banner->step));
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 |
                (NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix) << 25);
        }
        for (half = 0; half < 2; half++) {
            int offset = 0x8f00 + (width << 6) * (frame * 2 + half);

            setPosition(&sprite, 78 - width / 2, 64 + half * 64);
            setTile(&sprite, offset / 128);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
        if (banner->step >= 96) {
            banner->mode = 0;
        }
        return;
    }
    }
}
