typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Ov000Texture Ov000Texture;

typedef struct {
    const char *paths[4];
} PathList;

typedef struct {
    u8 pad0[0x54];
    void *unk54;
    Ov000Texture *unk58;
    u8 pad5c[0x80];
} Model;

typedef struct {
    u8 pad0[0x6900];
    Model unk6900;
    Ov000Texture *unk69dc;
    u8 pad69e0[4];
    int unk69e4_0 : 16;
    int unk69e4_16 : 9;
    int unk69e4_25 : 7;
    int unk69e8_0 : 9;
    int unk69e8_9 : 4;
    int unk69e8_13 : 19;
} Ov011_0227269c;

typedef struct {
    u8 pad0[0x9f4];
    u32 unk9f4_0 : 16;
    u32 unk9f4_16 : 3;
    u32 unk9f4_19 : 13;
} Ov011_0227906c;

typedef struct {
    u8 pad0[0xc9f4];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 13;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern const PathList data_ov011_0226bd88;
extern int data_ov011_0226c2e4[];

extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b92ac(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021ba390(Model *model);
/* 021bb588, 021bb5c0 and 021bb5d8 are defined with (void); they pass their arguments on. */
extern void func_ov000_021bb588(Model *model, Ov000Texture *texture);
extern void func_ov000_021bb5c0(Model *model, int width, int height);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb654(Model *model, int x, int y);
extern void func_ov000_021bb6cc(Model *model, u32 value);
extern int func_ov000_021b90cc(Ov000Texture *texture);
extern void func_ov000_021b9fdc(Model *model);
extern void *func_ov000_021b90b4(void *arg);

int func_ov011_0226251c(Ov011_0227269c *list, int message)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Model *model = &list->unk6900;
    int index = data_ov011_0227906c.unk9f4_16 - 1 > 2 ? 2 : work->unkc9f4_16 - 1;
    int mode = data_ov011_0226c2e4[0x350];
    PathList paths = data_ov011_0226bd88;
    Ov000Texture *texture;
    int x;
    int y;

    if (mode == 2 && index != 0) {
        index = 3;
    }
    if (list->unk69e8_9 == index && message != 10) {
        return 1;
    }
    switch (message) {
    case 1:
        list->unk69dc = func_ov000_021b9650(0, func_02006d98(paths.paths[index], 4));
        func_ov000_021b92ac(list->unk69dc);
        break;
    case 2:
        x = list->unk69e4_16;
        y = list->unk69e8_0;
        texture = func_ov000_021ba390(model);
        func_ov000_021bb588(model, list->unk69dc);
        func_ov000_021bb628(model, 0x30000, 0x10000, 0xc0000, 0x8f000);
        func_ov000_021bb5c0(model, 0xc0000, 0x90000);
        func_ov000_021bb654(model, x << 12, y << 12);
        func_ov000_021bb6cc(model, 1);
        func_ov000_021bb5d8(model, 0x6a);
        list->unk69dc = texture;
        break;
    case 3:
        if (list->unk69dc != 0) {
            func_ov000_021b90cc(list->unk69dc);
            list->unk69dc = 0;
        }
        list->unk69e8_9 = index;
        return 1;
    case 10:
        texture = func_ov000_021ba390(model);
        func_ov000_021b9fdc(model);
        func_ov000_021b90b4(texture);
        break;
    default:
        return 1;
    }
    return 0;
}
