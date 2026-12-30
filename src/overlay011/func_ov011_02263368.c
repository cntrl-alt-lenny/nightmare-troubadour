typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xdc];
} Ov000Unk;

typedef struct {
    Ov000Unk unk0;
    Ov000Unk unkdc;
    u8 pad1b8[0xe0];
    u32 unk298_0 : 4;
    u32 unk298_4 : 28;
} Ov011_02279088;

typedef struct {
    u8 x;
    u8 y;
} Position;

typedef struct {
    Position unk0[3][4];
} PositionTable;

extern Ov000Unk data_ov011_02279088[];
extern const PositionTable data_ov011_0226bde0;
extern int data_ov011_0226c2e4[];

extern void func_ov011_0225f2c4(Ov000Unk *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb654(Ov000Unk *obj, int x, int y);
/* These two are defined with (void) and pass r0 and r1 on to their callee. */
extern void func_ov000_021bb6b4(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021bb5d8(Ov000Unk *obj, int value);

void func_ov011_02263368(int index) {
    Ov011_02279088 *work = (Ov011_02279088 *)data_ov011_02279088;
    Ov000Unk *obj = &work->unkdc;
    PositionTable table = data_ov011_0226bde0;
    Position *position;
    int column;

    if (index == work->unk298_0) {
        return;
    }
    if (index == 0) {
        func_ov000_021bb6b4(obj, 0);
    } else {
        column = index - 1;
        if (column > 2) {
            column = 2;
        }
        position = &table.unk0[data_ov011_0226c2e4[0x350]][column];
        func_ov011_0225f2c4(obj, 0, (data_ov011_0226c2e4[0x350] == 2 && index > 1 ? 4 : index) + 8, 0);
        func_ov000_021bb654(obj, position->x << 12, position->y << 12);
        func_ov000_021bb5d8(obj, 0x6e);
        func_ov000_021bb6b4(obj, 1);
    }
    work->unk298_0 = (u8)index;
}
