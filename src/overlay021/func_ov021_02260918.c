typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    char pad0[4];
    int unk4;
    int unk8;
    char padc[0x40];
    int unk4c;
    char pad50[0x2c];
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
} Unk_ov021_022622e0;

typedef struct {
    char pad0[0x2c];
    u32 unk2c;
} Struct_02094160;

extern Unk_ov021_022622e0 data_ov021_022622e0;
extern const short gSinCosTable[];
extern Struct_02094160 gSharedState;
extern const int data_ov021_0226206c[];

extern Sprite *SpriteList_SetAffine(int engine, int index, int scaleX, int scaleY, int angle, int *matrix);
extern void *func_020060f0(int arg0, int arg1);
extern void MIi_CpuCopy16(const void *src, void *dst, unsigned int size);

static inline void SetSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetSpriteMode(Sprite *sprite, int mode) {
    sprite->attr = (sprite->attr & ~0xc00) | (mode << 10);
}

static inline void SetSpriteAffine(Sprite *sprite, int flags, int index) {
    sprite->attr = (sprite->attr & 0xc1fffcff) | flags | (index << 25);
}

void func_ov021_02260918(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    Sprite sprite;
    int row;
    int x;
    int i;
    int y;

    if ((work->unk84 & 0xff) == 0) {
        work->unk80++;
    }
    sprite.attr = 0xc0002000;
    sprite.tile = 0x3a00;
    row = (work->unk80 & 0x40) ? 0 : 1;
    if (data_ov021_022622e0.unk88 < 0x62) {
        for (x = -(0x3f - (work->unk80 & 0x3f)) / 2; x < 0x120; x += 0x20) {
            SetSpritePosition(&sprite, x - 0x20, row * 0x1b + 0x14 - data_ov021_022622e0.unk88);
            MIi_CpuCopy16(&sprite, func_020060f0(1, 0), 6);
            row = 1 - row;
        }
    } else if (data_ov021_022622e0.unk88 > 0x9e) {
        if ((work->unk84 & 0xff) != 0) {
            int matrix[4];
            int scale = gSinCosTable[((work->unk84 * 0x100 + 0x80) >> 4) * 2 + 1];

            SpriteList_SetAffine(2, 0, scale < 0 ? -scale : scale, 0x1000, 0, matrix);
        }
        x = -(work->unk80 & 0x3f) / 2;
        for (i = 0; i < 10; i++) {
            sprite.tile = (sprite.tile & ~0x3ff) | 0x200;
            SetSpriteMode(&sprite, 0);
            sprite.tile = (sprite.tile & ~0xf000) | 0x3000;
            SetSpriteAffine(&sprite, 0, 0);
            y = row * 0x1b + 0x71 - (data_ov021_022622e0.unk88 - 0x100);
            if (i >= 4 && i < 7) {
                if ((work->unk84 & 0xff) != 0) {
                    SetSpriteAffine(&sprite, 0x100, 0);
                }
                if (((work->unk84 + 0x40) & 0xff) >= 0x80) {
                    int frame;

                    sprite.tile = (sprite.tile & ~0x3ff) | 0x220;
                    frame = (i - 2) % 3;
                    if (frame == work->unk4c && work->unk7c == 0) {
                        if (work->unk4 >= 7 && work->unk4 <= 15) {
                            int glow = work->unk4 == 7 ? data_ov021_0226206c[gSharedState.unk2c / 8 % 6] : 0;

                            sprite.tile = (sprite.tile & ~0x3ff) | ((glow * 0x1000 + 0x4000) / 128);
                        }
                        if (work->unk4 == 7 || (work->unk4 == 8 && (work->unk8 & 0x20) == 0)) {
                            Sprite cursor;

                            cursor.tile = 0x3900;
                            cursor.attr = (((x - 0x20) & 0x1ff) << 16) | (((y - 0x20) & 0xff) | 0xc0002000);
                            MIi_CpuCopy16(&cursor, func_020060f0(2, 1), 6);
                        }
                    }
                    {
                        Sprite icon;

                        icon.attr = (((x - 0x10) & 0x1ff) << 16) | (((y - 0x10) & 0xff) | 0x80002000) | 0x100;
                        icon.tile = ((frame * 0x400 + 0x12000) / 128) | 0x3800;
                        MIi_CpuCopy16(&icon, func_020060f0(2, 0), 6);
                    }
                }
            }
            SetSpritePosition(&sprite, x - 0x20, y - 0x20);
            MIi_CpuCopy16(&sprite, func_020060f0(2, 2), 6);
            row = 1 - row;
            x += 0x20;
        }
    }
}
