typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xdc];
} Ov000Unk;

typedef struct {
    u8 pad0[0xc30];
    int unkc30;
} UnkStruct_0227aa78;

typedef struct {
    u8 pad0[0x478];
    Ov000Unk unk478[10];
    Ov000Unk unkd10[2];
} Ov011_02279a78;

typedef struct {
    u32 unk0;
    u32 unk4_0 : 3;
} Struct_02096fa8;

typedef struct {
    u8 x;
    u8 y;
} Position;

typedef struct {
    Position unk0[4];
} PositionTable;

typedef struct {
    u8 x;
    u8 y;
    u8 count;
} NumberLayout;

typedef struct {
    NumberLayout unk0[4];
} NumberLayoutTable;

extern UnkStruct_0227aa78 data_ov011_0227aa78;
extern Ov000Unk data_ov011_02279b80[];
extern const PositionTable data_ov011_0226bf28;
extern Ov011_02279a78 data_ov011_02279a78;
extern const NumberLayoutTable data_ov011_0226bf38;
extern int data_ov011_0226c2e4[];
extern Struct_02096fa8 data_02096fa8;

extern u32 func_ov011_02263070(void);
extern int func_ov011_0225f2c4(Ov000Unk *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb654(Ov000Unk *obj, int x, int y);
/* Defined with (void); it passes r0 and r1 on to its callee. */
extern void func_ov000_021bb5d8(Ov000Unk *obj, int value);
/* Defined with (void); it passes r0 and r1 on to its callee. */
extern void func_ov000_021bb6b4(Ov000Unk *obj, u32 value);
extern int func_ov000_021bc9f4(int id);
extern void func_ov011_02263d24(Ov000Unk *objs, int arg1, int value, int x, unsigned int y, int width, int count, int fill);

int func_ov011_022658f0(void) {
    Ov011_02279a78 *data = &data_ov011_02279a78;
    int priority = data_ov011_0227aa78.unkc30;
    Ov000Unk *obj = data_ov011_02279b80;
    u32 i;
    PositionTable positions = data_ov011_0226bf28;
    u32 selected = func_ov011_02263070() - 1;
    Position *position = positions.unk0;

    for (i = 0; i < 4; i++) {
        func_ov011_0225f2c4(obj, 0, i == selected ? 0x12 : 0x11, i);
        func_ov000_021bb654(obj, position->x << 12, position->y << 12);
        func_ov000_021bb5d8(obj, priority);
        func_ov000_021bb6b4(obj, 1);
        obj++;
        position++;
    }

    {
        int j;
        Ov000Unk *digits = data->unk478;
        NumberLayoutTable layouts = data_ov011_0226bf38;
        NumberLayout *layout = layouts.unk0;

        for (j = 0; j < 4; j++) {
            func_ov011_02263d24(digits, 6, func_ov000_021bc9f4(j), layout->x << 12,
                                layout->y << 12, 4, layout->count, 0);
            digits += layout->count;
            layout++;
        }
    }

    if (data_ov011_0226c2e4[0xd40 / 4] == 1) {
        Ov000Unk *objs = data->unkd10;
        int value = func_ov000_021bc9f4(2) - data_ov011_0226c2e4[0xd3c / 4];

        if (value < 0) {
            value = -value;
        }
        func_ov011_02263d24(objs, 6, value, 0x11000, 0x54000, 4, 2, 0);
    } else if (data_ov011_0226c2e4[0xd40 / 4] == 2) {
        Ov000Unk *objs = data->unkd10;
        int value = func_ov000_021bc9f4(4);

        if (value < 0) {
            value = -value;
        }
        func_ov011_02263d24(objs, 6, value, 0x10000, 0x79000, 4, 1, 0);
        func_ov011_0225f2c4(&objs[1], 0, 0x2f, 0);
        if (data_02096fa8.unk4_0 >= 3) {
            func_ov000_021bb654(&objs[1], 0xa000, 0x6e000);
        } else {
            func_ov000_021bb654(&objs[1], 0xb000, 0x6e000);
        }
        func_ov000_021bb5d8(&objs[1], priority);
        func_ov000_021bb6b4(&objs[1], 1);
    }
    return 1;
}
