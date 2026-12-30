typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    CellAnimation *unk10[2];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

typedef struct {
    char pad0[0x6c];
    int unk6c[2];
    int unk74[2];
    char pad7c[0x138];
    Unk_021c7b80 unk1b4;
} Unk_ov021_022622e0;

extern Unk_ov021_022622e0 data_ov021_022622e0;

extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void *func_020060f0(int arg0, int arg1);
extern void MIi_CpuCopy16(const void *src, void *dst, unsigned int size);
extern BOOL Wireless_HasActivity(void);
extern int Wireless_GetLinkLevel(void);
extern void func_ov021_02261ebc(Unk_021c7b80 *arg0, void *arg1, int x, int y, int arg4, int arg5);

static inline void SetSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov021_022613a8(int arg0, int x, int y, int arg3) {
    Sprite sprite;
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    int left;
    int i;
    int j;

    CellAnimation_SetFrame(work->unk1b4.unk10[0], arg0);
    sprite.attr = 0xc0002000;
    sprite.tile = 0x4800;
    sprite.tile = (sprite.tile & ~0x3ff) | ((0x12c00 + arg0 * 0x1000) / 128);
    SetSpritePosition(&sprite, x + (arg0 != 0 ? 0x40 : -0x70), y - 0x14);
    MIi_CpuCopy16(&sprite, func_020060f0(arg3, 0), 6);

    sprite.attr = (sprite.attr & 0x3fff3fff) | 0x80004000;
    sprite.attr &= ~0x2000;
    sprite.attr &= ~0xc00;
    sprite.tile &= ~0xf000;
    left = x + (arg0 != 0 ? 0 : 4);
    for (i = 0; i < 4; i++) {
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x15000 + arg0 * 0x400 + i * 0x100) / 128);
        SetSpritePosition(&sprite, left - work->unk6c[arg0] / 2 + i * 32, y - 0x10);
        MIi_CpuCopy16(&sprite, func_020060f0(arg3, 0), 6);
    }
    for (j = 0; j < 4; j++) {
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x15800 + arg0 * 0x400 + j * 0x100) / 128);
        SetSpritePosition(&sprite, left - work->unk74[arg0] / 2 + j * 32, y + 6);
        MIi_CpuCopy16(&sprite, func_020060f0(arg3, 0), 6);
    }
    if (arg0 != 0 && Wireless_HasActivity()) {
        sprite.tile = ((0x14c00 + Wireless_GetLinkLevel() * 0x100) / 128) | 0x5800;
        sprite.attr = (((x + 0x60) & 0x1ff) << 16) | (((y - 0x14) & 0xff) | 0x40002000);
        MIi_CpuCopy16(&sprite, func_020060f0(arg3, 0), 6);
    }
    func_ov021_02261ebc(&work->unk1b4,(void *)arg3, x, y, 2, 0);
}
