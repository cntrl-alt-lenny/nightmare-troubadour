typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x54];
    void *unk54;
    char *unk58;
    char pad5c[0x58];
    int unkb4;
    char padb8[0x24];
} Model;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} Ov000Texture;

typedef struct {
    Model unk0[25];
    int *unk157c;
    Ov000Texture *unk1580;
    u16 unk1584;
    u16 unk1586;
    u32 unk1588_0 : 16;
    u32 unk1588_16 : 1;
    u32 unk1588_17 : 15;
} Obj;

typedef struct {
    char pad0[0xc9e0];
    int unkc9e0;
} Ov011_0226d06c;

extern Ov011_0226d06c data_ov011_0226d06c;
extern char *Card_GetName(int id);
extern Ov000Texture *func_ov000_021ba398(int a, int b, int index, const char *text, int d, int e, int f);
extern int func_ov000_021b92ac(Ov000Texture *texture);
extern char *func_ov000_021ba390(Model *model);
extern void func_ov000_021ba008(Model *model, int *res);
extern int func_ov000_021b90cc(Ov000Texture *texture);
extern void func_ov000_021bb628(Model *model, int x, int y, int z, int w);
/* The sources of the next three declare no parameters, but the registers
   are set here and handed on. */
extern void func_ov000_021bb5c0(Model *model, int x, int y);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021bb6b4(Model *model, unsigned int value);
extern void func_0203abf4(void *obj, int value);

int func_ov011_0226401c(Obj *obj, int step)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Model *model = &obj->unk0[1];
    Ov000Texture *texture;

    switch (step) {
    case 1:
        texture = (Ov000Texture *)func_ov000_021ba398(5, 1, 0, Card_GetName(obj->unk1584), 0x20, 2, 0xc);
        func_ov000_021b92ac(texture);
        obj->unk1580 = texture;
        break;
    case 2:
        texture = (Ov000Texture *)func_ov000_021ba390(model);
        func_ov000_021ba008(model, (int *)obj->unk1580);
        if (obj->unk1588_16) {
            func_ov000_021b90cc(texture);
        }
        func_ov000_021bb628(model, 0, 0, 0x96000, 0xe000);
        func_ov000_021bb5c0(model, 0x96000, 0xe000);
        func_ov000_021bb5d8(model, work->unkc9e0);
        func_ov000_021bb6b4(model, 1);
        func_0203abf4(model->unk54, 0x7fff);
        obj->unk1588_16 = 1;
        return 1;
    default:
        return 1;
    }
    return 0;
}
