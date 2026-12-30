typedef struct {
    char pad0[0x54];
    void *unk54;
    int *unk58;
    char pad5c[0x58];
    int unkb4;
    char padb8[0x24];
} Model;

typedef struct {
    Model unk0[25];
    int *unk157c;
    char pad1580[4];
    unsigned short unk1584;
    unsigned short unk1586;
} Obj;

typedef struct {
    char pad0[0xc9e0];
    int unkc9e0;
} Ov011_0226d06c;

extern Ov011_0226d06c data_ov011_0226d06c;
extern int func_ov000_021bdad8(int id, int **out);
extern void func_ov000_021ba074(Model *model, int *res);
extern void func_ov000_021bda5c(int id);
/* The sources of the next three declare no parameters, but the registers
   are set here and handed on. */
extern void func_ov000_021bb5c0(Model *model, int x, int y);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021bb6b4(Model *model, unsigned int value);
extern void func_ov000_021bb628(Model *model, int x, int y, int z, int w);
extern void func_0203abf4(void *obj, int value);

int func_ov011_02263f34(Obj *obj, int step)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    switch (step) {
    case 1:
        func_ov000_021bdad8(obj->unk1584, &obj->unk157c);
        break;
    case 2:
        func_ov000_021ba074(&obj->unk0[0], obj->unk157c);
        if (obj->unk1586 != 0) {
            func_ov000_021bda5c(obj->unk1586);
        }
        func_ov000_021bb5c0(&obj->unk0[0], 0x12000, 0x18000);
        func_ov000_021bb5d8(&obj->unk0[0], work->unkc9e0);
        func_ov000_021bb628(&obj->unk0[0], 0, 0, 0x20000, 0x20000);
        func_ov000_021bb6b4(&obj->unk0[0], 1);
        func_0203abf4(obj->unk0[0].unk54, 0x7fff);
        return 1;
    default:
        return 1;
    }
    return 0;
}
