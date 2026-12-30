typedef unsigned char u8;
typedef unsigned short u16;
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
    Model unkdc;
    Model unk1b8;
    Ov000Texture *unk294;
    u16 unk298;
    u16 unk29a;
    u32 unk29c_0 : 4;
    u32 unk29c_4 : 8;
    u32 unk29c_12 : 8;
    u32 unk29c_20 : 12;
} Entry;

typedef struct {
    Entry unk0[40];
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

extern Ov011_0227269c data_ov011_0227269c;

extern int func_ov000_021bdad8(int id, Ov000Texture **out);
extern void func_ov000_021bda5c(int id);
/* 021bb6b4, 021bb5c0 and 021bb5d8 are defined with (void); they pass their arguments on. */
extern void func_ov000_021bb6b4(Model *model, u32 value);
extern void func_ov000_021bb5c0(Model *model, int width, int height);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021ba074(Model *model, Ov000Texture *texture);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb670(Model *model, int x, int y);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
extern void func_0203abf4(void *obj, int value);
extern void func_ov000_021bb68c(Model *model, u32 value);
/* Its definition names only the first parameter; r1 is set for it here. */
extern int func_ov000_021bb710(Model *model, int value);
extern void func_ov000_021b9fdc(Model *model);

int func_ov011_02262750(Entry *entry, int message)
{
    Ov011_0227269c *list = &data_ov011_0227269c;
    Model *model = &entry->unk0;
    int x;
    int y;

    switch (message) {
    case 1:
        func_ov000_021bdad8(entry->unk298, &entry->unk294);
        break;
    case -1:
        if (entry->unk29a != 0) {
            func_ov000_021bda5c(entry->unk29a);
        }
        entry->unk29a = entry->unk298;
        break;
    case -2:
        func_ov000_021bb6b4(model, 0);
        break;
    case 2:
        x = entry->unk29c_4 + list->unk69e4_16;
        y = entry->unk29c_12 + list->unk69e8_0;
        func_ov000_021ba074(model, entry->unk294);
        func_ov000_021bb5c0(model, 0x12000, 0x18000);
        func_ov000_021bb670(model, x << 12, y << 12);
        func_ov000_021bb5d8(model, 0x69);
        func_ov000_021bb628(model, 0, 0, 0x20000, 0x20000);
        func_0203abf4(model->unk54, 0x7fff);
        func_ov000_021bb6b4(model, 1);
        func_ov000_021bb68c(model, 1);
        func_ov000_021bb710(model, 0x1f);
        break;
    case 5:
        x = entry->unk29c_4 + list->unk69e4_16;
        y = entry->unk29c_12 + list->unk69e8_0;
        func_ov000_021bb670(model, x << 12, y << 12);
        func_ov000_021bb6b4(model, 1);
        func_ov000_021bb68c(model, 1);
        func_0203abf4(model->unk54, 0x7fff);
        return 1;
    case 10:
        func_ov000_021b9fdc(model);
        if (entry->unk29a != 0) {
            func_ov000_021bda5c(entry->unk29a);
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
