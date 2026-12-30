typedef unsigned char u8;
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
    char pad50[0x34];
    int unk84;
} Unk_ov021_022622e0;

extern Unk_ov021_022622e0 data_ov021_022622e0;
extern const short gSinCosTable[];

extern Sprite *SpriteList_SetAffine(int engine, int index, int scaleX, int scaleY, int angle, int *matrix);
extern void *func_020060f0(int arg0, int arg1);
extern void MIi_CpuCopy16(const void *src, void *dst, unsigned int size);

void func_ov021_02260754(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    int y = 0x40;
    int angle = 0;
    int frame;
    Sprite sprite;

    switch (work->unk4) {
    case 5:
        angle = 0x80;
        y += work->unk84 - 0x80;
        break;
    case 6:
        angle = work->unk8 / 2 + 0x80;
        break;
    case 7:
        break;
    case 8:
        if (work->unk8 > 0x80) {
            angle = work->unk8 - 0x80;
        }
        break;
    case 9:
        angle = 0x80;
        y -= work->unk8;
        break;
    case 14:
        angle = 0x80;
        y += work->unk8 - 0x100;
        break;
    default:
        return;
    }
    frame = 0;
    if (((angle + 0x40) & 0xff) < 0x80) {
        frame = work->unk4c + 1;
    }
    if (y < -0x20) {
        return;
    }
    sprite.attr = ((y - 0x20) & 0xff) | 0xc0602000;
    sprite.tile = (frame * 0x1000 / 128) | 0x3800;
    if ((angle & 0x7f) > 0) {
        int matrix[4];
        int scale = gSinCosTable[((angle * 0x100 + 0x80) >> 4) * 2 + 1];

        sprite.attr = (sprite.attr & 0xc1fffcff) | 0x2000100;
        SpriteList_SetAffine(2, 1, scale < 0 ? -scale : scale, 0x1000, 0, matrix);
    }
    MIi_CpuCopy16(&sprite, func_020060f0(2, 0), 6);
}
