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
    Ov000Texture *unkdc;
    u32 unke0_0 : 1;
    u32 unke0_1 : 31;
} UnkStruct_0227c9b0;

typedef struct {
    u8 pad0[0x232c];
    int unk232c_0 : 9;
    int unk232c_9 : 9;
    int unk232c_18 : 14;
} UnkStruct_0227b6c8;

typedef struct {
    u8 x;
    u8 y;
} UnkOffset;

typedef struct {
    UnkOffset unk0[6];
} UnkStruct_0226c028;

extern UnkStruct_0227c9b0 data_ov011_0227c9b0[6];
extern const u16 data_ov011_0226bbdc[6];
extern const UnkStruct_0226c028 data_ov011_0226c028;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;

typedef struct TextState TextState;
typedef void (*DrawText)(TextState *text, const char *string, char *tiles, int x, int y, int size);

extern void func_02000fd0(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void func_020011ec(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern char *GameText_Get(int id);
extern int func_020590c8(const char *text);
extern int func_02000d5c(const char *text, int size);
extern unsigned int func_ov000_021bacec(int index);
extern Ov000Texture *func_ov000_021ba414(int, int, char *, int, int, int, int, unsigned int, unsigned int, int, DrawText);
extern int func_ov000_021b92ac(Ov000Texture *arg0);
extern Ov000Texture *func_ov000_021ba390(Model *self);
extern void func_ov000_021ba008(Model *model, Ov000Texture *res);
extern int func_ov000_021b90cc(Ov000Texture *texture);
extern void *func_ov000_021b90b4(void *arg);
extern void func_ov000_021b9fdc(Model *model);
extern void func_ov000_021bb628(Model *model, int x, int y, int width, int height);
/* The next four are defined with fewer parameters; they pass their arguments on. */
extern void func_ov000_021bb5c0(Model *model, int width, int height);
extern void func_ov000_021bb654(Model *model, int x, int y);
extern void func_ov000_021bb6b4(Model *model, unsigned int value);
extern void func_ov000_021bb5d8(Model *model, int value);

int func_ov011_02268374(int message) {
    UnkStruct_0227c9b0 *obj = data_ov011_0227c9b0;
    int i;

    switch (message) {
    case 1:
        for (i = 0; i < sizeof(data_ov011_0226bbdc) / sizeof(data_ov011_0226bbdc[0]); obj++, i++) {
            DrawText draw;
            int id;
            Ov000Texture *texture;
            char *text;

            id = data_ov011_0226bbdc[i];
            draw = func_02000fd0;
            if (i < 2) {
                draw = func_020011ec;
            }
            if ((u32)func_020590c8(GameText_Get(id)) > 6) {
                text = GameText_Get(id);
                texture = func_ov000_021ba414(4, 1, text, 0x10, 2, 0xc, 4, func_ov000_021bacec(0), 0x2d28, 0x22, draw);
            } else {
                text = GameText_Get(id);
                texture = func_ov000_021ba414(3, 1, text, 8, 2, 0xc, 4, func_ov000_021bacec(0), 0x2d28, 0x22, draw);
            }
            func_ov000_021b92ac(texture);
            obj->unkdc = texture;
        }
        break;
    case 2: {
        UnkStruct_0226c028 offsets = data_ov011_0226c028;
        UnkStruct_0227b6c8 *work = &data_ov011_0227b6c8;
        int i;

        for (i = 0; i < sizeof(data_ov011_0226bbdc) / sizeof(data_ov011_0226bbdc[0]); i++, obj++) {
            Ov000Texture *texture;
            int x;
            int y;

            x = work->unk232c_0;
            y = work->unk232c_9;
            texture = func_ov000_021ba390(&obj->unk0);
            func_ov000_021ba008(&obj->unk0, obj->unkdc);
            if (obj->unke0_0) {
                func_ov000_021b90cc(texture);
            }
            if (i == 5) {
                x += 12 - func_02000d5c(GameText_Get(0x11f), 12) / 2;
            }
            if ((u32)func_020590c8(GameText_Get(data_ov011_0226bbdc[i])) > 6) {
                func_ov000_021bb628(&obj->unk0, 0, 0, 0x80000, 0x10000);
                func_ov000_021bb5c0(&obj->unk0, 0x80000, 0x10000);
            } else {
                func_ov000_021bb628(&obj->unk0, 0, 0, 0x40000, 0x10000);
                func_ov000_021bb5c0(&obj->unk0, 0x40000, 0x10000);
            }
            func_ov000_021bb654(&obj->unk0, (x + offsets.unk0[i].x) << 12, (y + offsets.unk0[i].y) << 12);
            func_ov000_021bb6b4(&obj->unk0, 1);
            func_ov000_021bb5d8(&obj->unk0, 4);
            obj->unke0_0 = 1;
        }
        return 1;
    }
    case 10:
        for (i = 0; i < sizeof(data_ov011_0226bbdc) / sizeof(data_ov011_0226bbdc[0]); i++, obj++) {
            Ov000Texture *texture = func_ov000_021ba390(&obj->unk0);

            func_ov000_021b9fdc(&obj->unk0);
            func_ov000_021b90b4(texture);
            obj->unke0_0 = 0;
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
