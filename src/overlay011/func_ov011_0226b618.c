typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Ov000Texture Ov000Texture;

typedef struct {
    const char *paths[1];
} PathList;

typedef struct {
    u8 pad0[0x54];
    void *unk54;
    Ov000Texture *unk58;
    u8 pad5c[0x80];
} Model;

typedef struct {
    Model unk0;
    Ov000Texture *unkdc;
    Model unke0;
    u8 pad1bc[0xa40];
    u32 unkbfc_0 : 4;
    u32 unkbfc_4 : 4;
    u32 unkbfd : 8;
    u32 unkbfe : 8;
    u32 unkbff : 8;
    u32 unkc00_0 : 8;
    u32 unkc00_8 : 8;
    u32 unkc00_16 : 1;
    u32 unkc00_17 : 4;
} Ov011_0227da00;

extern const PathList data_ov011_0226c244;
extern Ov011_0227da00 data_ov011_0227da00;
extern Model data_ov011_0227dae0;
extern Model data_ov011_0227e520;

extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b92ac(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021ba390(Model *model);
/* bb588, bb5c0 and bb5d8 are defined with (void); they pass their arguments on. */
extern void func_ov000_021bb588(Model *model, Ov000Texture *res);
extern void func_ov000_021bb5c0(Model *model, int width, int height);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
extern void func_ov000_021bb654(Model *model, int x, int y);
extern int func_ov011_0225f2c4(Model *model, int arg1, int index, int arg3);
extern void func_ov000_021b9fdc(Model *model);
extern void *func_ov000_021b90b4(void *arg);

int func_ov011_0226b618(int state) {
    PathList list = data_ov011_0226c244;
    Ov011_0227da00 *ptr = &data_ov011_0227da00;
    Model *model1 = &data_ov011_0227dae0;
    Model *model2 = &data_ov011_0227e520;
    Ov000Texture *texture;
    int x;
    int y;

    switch (state) {
    case 1:
        ptr->unkdc = func_ov000_021b9650(0, func_02006d98(list.paths[0], 4));
        func_ov000_021b92ac(ptr->unkdc);
        break;
    case 2:
        x = ptr->unkc00_0;
        y = ptr->unkc00_8;
        texture = func_ov000_021ba390(&ptr->unk0);
        func_ov000_021bb588(&ptr->unk0, ptr->unkdc);
        func_ov000_021bb628(&ptr->unk0, 0, 0, 0x100000, 0xa1000);
        func_ov000_021bb5c0(&ptr->unk0, 0x100000, 0xa1000);
        func_ov000_021bb654(&ptr->unk0, x << 12, (y << 12) - 0x800);
        func_ov000_021bb5d8(&ptr->unk0, 8);
        func_ov000_021bb588(model1, ptr->unkdc);
        func_ov000_021bb628(model1, 0, 0xa0800, 0x100000, 0x18000);
        func_ov000_021bb5c0(model1, 0x100000, 0x18000);
        func_ov000_021bb654(&ptr->unke0, 0x100000, (ptr->unkbfc_0 * 0x1a + 0x18) << 12);
        func_ov000_021bb5d8(model1, 8);
        func_ov011_0225f2c4(model2, 0, 0x2c, 0);
        func_ov000_021bb654(model2, 0x10000, 0x18000);
        func_ov000_021bb5d8(model2, 7);
        ptr->unkdc = texture;
        ptr->unkc00_16 = 1;
        return 1;
    case 10:
        texture = func_ov000_021ba390(&ptr->unk0);
        func_ov000_021b9fdc(&ptr->unk0);
        func_ov000_021b90b4(texture);
        func_ov000_021ba390(model1);
        func_ov000_021b9fdc(model1);
        func_ov000_021ba390(model2);
        func_ov000_021b9fdc(model2);
        ptr->unkc00_16 = 0;
        return 1;
    default:
        return 1;
    }
    return 0;
}
