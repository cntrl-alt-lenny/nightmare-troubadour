typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    unsigned short from, to, current;
} OamArea;

typedef struct {
    int index;
    OamArea sprites, matrices;
    unsigned short id, pad12;
    int copyWholeRange;
} OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    u16 active;
    u16 unk2_0 : 1;
    u16 area : 5;
    u16 unk2_6 : 10;
    char pad4[0x14];
    int unk18[5];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
    u16 unk74[16];
} Ov020ActionMenu;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    char pad0[0xa4];
    int unkA4;
    int unkA8;
    int unkAC;
} Unk_02282ac8;

typedef struct {
    char pad0[0x2c];
    int unk2c;
} Struct_02094160;

extern Struct_02096fa8 data_02096fa8;
extern Unk_02282ac8 data_ov020_02282ac8;
extern OamManager gOv020_BoardOamManager;
extern Struct_02094160 gSharedState;
extern const char data_ov020_0227da14[];

extern unsigned int Touch_IsHeld(void);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern int NNS_G2dEntryOamManagerAffine(OamManager *s, int *values);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void func_020420c8(int *matrix, int x, int y);
extern int func_ov020_0226acd0(Ov020ActionMenu *menu, int action);

void func_ov020_02269f5c(Ov020ActionMenu *menu) {
    Sprite sprite;
    int x;
    int j;
    int i;
    int frame;

    for (j = 0; j < 5; j++) {
        menu->unk18[j]++;
    }
    x = data_02096fa8.unk4_3 ? 0xd0 : 0;
    sprite.attr = 0xc0004000;
    sprite.tile = 0x1400;
    if (menu->active != 0 && data_ov020_02282ac8.unkA8 == 1 &&
            (!Touch_IsHeld() || menu->unk6c != 0)) {
        u16 colors[16];
        int fade;
        int y = menu->unk68 * 0x24;

        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
        sprite.tile = (sprite.tile & ~0x3ff) | 0x28;
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        fade = (gSharedState.unk2c & 0x1f) - 0x10;
        if (fade < 0) {
            fade = -fade;
        }
        fade = 0x100 - fade * 16;
        for (j = 0; j < 16; j++) {
            int color = menu->unk74[j];
            int r = color & 0x1f;
            int g = (color & 0x3e0) >> 5;
            int b = (color & 0x7c00) >> 10;

            r = ((r - 0x1f) * fade >> 8) + 0x1f;
            g = ((g - 0x1f) * fade >> 8) + 0x1f;
            b = ((b - 0x1f) * fade >> 8) + 0x1f;
            colors[j] = r | (g << 5) | (b << 10);
        }
        MIi_CpuCopyFast(colors, (void *)0x5000620, sizeof(colors));
    }
    sprite.attr |= 0x2000;
    for (i = 0; i < 5; i++) {
        if (menu->actions[i] >= 0 && menu->unk54[i] != 0) {
            int tile;
            int palette;

            frame = 0;
            if (menu->unk54[i] >= 4) {
                if (menu->unk68 == i && (menu->unk6c != 0 || menu->unk70 != 0)) {
                    frame = 1 - menu->unk70 / 2 % 2;
                }
                sprite.attr = sprite.attr & 0xc1fffcff;
            } else {
                int matrix[4];

                func_020420c8(matrix, 0x1000, 4 / menu->unk54[i] << 12);
                sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 |
                    (NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix) << 25);
            }
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((i * 0x24) & 0xff) | ((x & 0x1ff) << 16);
            tile = (func_ov020_0226acd0(menu, menu->actions[i]) + frame * 0x800) / 128;
            sprite.tile = (sprite.tile & ~0x3ff) | tile;
            palette = data_ov020_0227da14[menu->actions[i]];
            sprite.attr &= ~0xc00;
            sprite.tile = (sprite.tile & ~0xf000) | (palette << 12);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
    }
}
