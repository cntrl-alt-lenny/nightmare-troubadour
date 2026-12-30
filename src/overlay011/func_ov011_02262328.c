typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xdc];
} Ov000Unk;

typedef struct {
    Ov000Unk unk0;
    Ov000Unk unkdc;
    Ov000Unk unk1b8;
    u8 pad294[4];
    u16 unk298;
    u8 pad29a[2];
    u32 unk29c_0 : 4;
    u32 unk29c_4 : 8;
    u32 unk29c_12 : 8;
    u32 unk29c_20 : 12;
} Work;

typedef struct {
    u8 pad0[0x9d8];
    int unk9d8;
    int unk9dc;
} Ov011_0227906c;

extern Ov011_0227906c data_ov011_0227906c;
extern u8 data_ov011_0226bb84[];

/* Defined with (void); it passes r0 and r1 on to its callee. */
extern void func_ov000_021bb6b4(Ov000Unk *obj, u32 value);
extern void func_ov011_0225f2c4(Ov000Unk *obj, int, int, int);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021bb670(Ov000Unk *obj, int x, int y);
extern int func_02027604(int id);
extern void func_ov000_021b9fdc(Ov000Unk *obj);

int func_ov011_02262328(Work *work, int message)
{
    int x = work->unk29c_4 + data_ov011_0227906c.unk9d8;
    int y = work->unk29c_12 + data_ov011_0227906c.unk9dc;
    Ov000Unk *first = &work->unkdc;
    Ov000Unk *second = &work->unk1b8;
    u8 *offset = data_ov011_0226bb84;
    int count;

    switch (message) {
    case -2:
        func_ov000_021bb6b4(first, 0);
        func_ov000_021bb6b4(second, 0);
        break;
    case 1:
        break;
    case 2:
        count = work->unk29c_0;
        if (count > 1U) {
            func_ov011_0225f2c4(first, 0, 0x1e, count);
            func_ov000_021bb670(first, (x + 9) << 12, (y + 8) << 12);
            func_ov000_021bb6b4(first, 1);
        } else {
            func_ov000_021bb6b4(first, 0);
        }
        count = func_02027604(work->unk298);
        if (count < 3) {
            func_ov011_0225f2c4(second, 0, 0x36, count);
            func_ov000_021bb670(second, (x - 5 + offset[0]) << 12, (y - 12 + offset[1]) << 12);
            func_ov000_021bb6b4(second, 1);
        } else {
            func_ov000_021bb6b4(second, 0);
        }
        return 1;
    case 5:
        func_ov000_021bb670(first, (x - 2) << 12, (y + 8) << 12);
        func_ov000_021bb670(second, (x + offset[0]) << 12, (y + offset[1]) << 12);
        return 1;
    case 10:
        func_ov000_021b9fdc(first);
        func_ov000_021b9fdc(second);
        return 1;
    default:
        return 1;
    }
    return 0;
}
