typedef unsigned short u16;

typedef struct {
    char pad0[0xc];
    int unkc;
    int unk10;
} Unk021beb4c;

typedef struct {
    u16 colors[16][16];
} Palette;

#define DB_BG_PLTT ((Palette *)0x05000400)

extern u16 data_ov008_021b6dc0[];

int func_ov008_021b69e8(Unk021beb4c *arg0) {
    u16 colors[16];
    int i;
    int level = arg0->unk10;

    if (level < 0) {
        level = 0;
    }
    for (i = 0; i < 16; i++) {
        int color = data_ov008_021b6dc0[i];
        int b = ((color >> 10) & 0x1f) * level / 100;
        int g = ((color >> 5) & 0x1f) * level / 100;
        int r = (color & 0x1f) * level / 100;

        colors[i] = (r & 0x1f) | ((u16)((b & 0x1f) << 10) | ((g & 0x1f) << 5));
    }
    for (i = 0; i < 16; i++) {
        DB_BG_PLTT->colors[1][i] = colors[i];
    }
    return 1;
}
