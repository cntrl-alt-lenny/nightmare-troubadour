typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Ov000Texture Ov000Texture;

typedef struct {
    u8 pad0[0x54];
    void *unk54;
    Ov000Texture *unk58;
    u8 pad5c[0x80];
} Model;

typedef struct {
    Model unk0;
    Ov000Texture *unkdc;
    u32 unke0_0 : 1;
    u32 unke0_1 : 31;
} Ov011_0227e0ac;

typedef struct {
    u8 pad0[0xc00];
    u32 unkc00_0 : 8;
    u32 unkc00_8 : 8;
    u32 unkc00_16 : 1;
    u32 unkc00_17 : 4;
} Ov011_0227da00;

extern Ov011_0227e0ac data_ov011_0227e0ac[5];
extern Ov011_0227da00 data_ov011_0227da00;

extern char *GameText_Get(int id);
extern unsigned int func_ov000_021bacec(int index);
typedef struct TextState TextState;
typedef void (*TextDrawFunc)(TextState *text, const char *string, char *tiles, int x, int y, int size);

extern void func_020011ec(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern Ov000Texture *func_ov000_021ba414(int, int, char *, int, int, int, int, unsigned int, unsigned int, int, TextDrawFunc);
extern int func_ov000_021b92ac(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021ba390(Model *model);
extern void func_ov000_021ba008(Model *model, Ov000Texture *res);
extern int func_ov000_021b90cc(Ov000Texture *texture);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
/* bb5c0, bb6b4 and bb5d8 are defined with (void); they pass their arguments on. */
extern void func_ov000_021bb5c0(Model *model, int width, int height);
extern void func_ov000_021bb654(Model *model, int x, int y);
extern void func_ov000_021bb6b4(Model *model, unsigned int value);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021b9fdc(Model *model);
extern void *func_ov000_021b90b4(void *arg);

int func_ov011_0226b3ec(int state) {
    u32 i;
    u32 j;
    u32 k;
    Ov000Texture *texture;
    char *text;
    int x;
    int y;
    Ov011_0227e0ac *item = data_ov011_0227e0ac;

    switch (state) {
    case 1:
        for (j = 0; j < 5; j++) {
            text = GameText_Get(j + 0x12b);
            texture = func_ov000_021ba414(5, 1, text, 0x20, 2, 0xc, 4, func_ov000_021bacec(0), 0x2d28, 0x20, func_020011ec);
            func_ov000_021b92ac(texture);
            item->unkdc = texture;
            item++;
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            x = data_ov011_0227da00.unkc00_0;
            y = data_ov011_0227da00.unkc00_8;
            texture = func_ov000_021ba390(&item->unk0);
            func_ov000_021ba008(&item->unk0, item->unkdc);
            if (item->unke0_0) {
                func_ov000_021b90cc(texture);
            }
            func_ov000_021bb628(&item->unk0, 0, 0, 0xa0000, 0x10000);
            func_ov000_021bb5c0(&item->unk0, 0xa0000, 0x10000);
            func_ov000_021bb654(&item->unk0, (x + 0x48) << 12, (y + 0x1e + i * 0x1a) << 12);
            func_ov000_021bb6b4(&item->unk0, 1);
            func_ov000_021bb5d8(&item->unk0, 7);
            item->unke0_0 = 1;
            item++;
        }
        return 1;
    case 10:
        for (k = 0; k < 5; k++, item++) {
            texture = func_ov000_021ba390(&item->unk0);
            func_ov000_021b9fdc(&item->unk0);
            func_ov000_021b90b4(texture);
            item->unke0_0 = 0;
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
