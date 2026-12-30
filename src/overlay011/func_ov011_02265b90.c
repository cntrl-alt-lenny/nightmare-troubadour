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
    char unke0[0x20];
    int unk100;
    u32 unk104_0 : 1;
    u32 unk104_1 : 4;
    u32 unk104_5 : 27;
    u8 pad108[0x1b28];
    int unk1c30;
} Ov011_02279a78;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Ov011_02279a78 data_ov011_02279a78;
extern Struct_02096fa8 data_02096fa8;

extern Ov000Texture *func_ov000_021ba390(Model *self);
extern void func_ov000_021b9fdc(Model *obj);
extern int func_ov000_021b90cc(Ov000Texture *texture);
extern void Text_SetWidthModeForLanguage(int language);
extern unsigned int func_ov000_021bacec(int index);
extern Ov000Texture *func_ov000_021ba414(int, int, char *, int, int, int, int, unsigned int, unsigned int, int, void (*)(void *, char *, int, int, int, int));
extern int func_ov000_021b92ac(Ov000Texture *arg0);
extern void func_ov000_021ba0c0(Model *model, Ov000Texture *res);
extern void func_ov000_021bb654(Model *self, int x, int y);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021bb6b4(Model *model, unsigned int value);
extern void func_0203abf4(void *obj, int value);
extern void func_0200125c(void *context, char *text, int tiles, int x, int y, int size);

int func_ov011_02265b90(int value) {
    Ov011_02279a78 *data = &data_ov011_02279a78;
    Ov000Texture *texture;
    unsigned int first;

    switch (value) {
    case 1:
        texture = func_ov000_021ba390(&data->unk0);
        func_ov000_021b9fdc(&data->unk0);
        if (data->unk104_0) {
            func_ov000_021b90cc(texture);
        }
        Text_SetWidthModeForLanguage(data->unk100);
        first = func_ov000_021bacec(0);
        texture = func_ov000_021ba414(4, 1, data->unke0, 0x10, 2, 0xc, 1, first,
                                      func_ov000_021bacec(2), 0x40, func_0200125c);
        func_ov000_021b92ac(texture);
        data->unkdc = texture;
        Text_SetWidthModeForLanguage(data_02096fa8.language);
        break;
    case 2:
        func_ov000_021ba390(&data->unk0);
        func_ov000_021ba0c0(&data->unk0, data->unkdc);
        func_ov000_021bb654(&data->unk0, 0x4000, 0x1000);
        func_ov000_021bb5d8(&data->unk0, data->unk1c30);
        func_ov000_021bb6b4(&data->unk0, 1);
        func_0203abf4(data->unk0.unk54, 0x7fff);
        data->unk104_0 = 1;
        return 1;
    default:
        return 1;
    }
    return 0;
}
