typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[4];
    int unk4;
    int unk8;
    u8 padC[0x14];
    u32 unk20;
} Ov015Entry;

typedef struct {
    u32 x : 9;
    u32 y : 9;
    u32 width : 7;
    u32 height : 7;
    u32 type : 4;
    u32 unk4_4 : 8;
    u32 unk4_12 : 2;
    u32 unk4_14 : 18;
} Ov015Placement;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
    u32 unk494_5 : 27;
} Ov015State;

typedef struct {
    u8 pad0[0x1490];
    u8 unk1490;
    u8 unk1491;
    u8 pad1492[2];
    u32 unk1494_0 : 5;
    u32 unk1494_5 : 27;
} Ov015Work;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 4;
    u32 unk494_4 : 1;
    u32 unk494_5 : 27;
} UnkStruct_02019a88;

extern Ov015State data_ov015_0226b4a8;
extern int data_ov015_0226a4a4;
extern Ov015Placement data_ov015_02269824[][16];
extern Ov015Work data_ov015_0226a4a8;
extern Ov015Entry data_ov015_0226b424[];
extern void func_ov015_02263ca4(Ov015Entry *entry, int type, int x, int y, int width, int height);
extern void func_ov015_02264840(Ov015Entry *entry, u32 value);
extern void func_ov015_022647f4(Ov015Entry *entry, u32 value);
extern int func_02013834(void);
extern int func_020180f8(void);
extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_ov015_02262eb4(void);

int func_ov015_02262a78(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int count = 0;
    Ov015Entry *entry = data_ov015_0226b424;
    Ov015Placement *placement;
    int flags;

    data_ov015_0226a4a4 = 0;
    placement = data_ov015_02269824[data_ov015_0226b4a8.unk494_0];
    while (placement->type != 13) {
        func_ov015_02263ca4(entry, placement->type, placement->x << 12, placement->y << 12, placement->width, placement->height);
        if (placement->unk4_4 != 0) {
            func_ov015_02264840(entry, placement->unk4_4);
        }
        if (placement->unk4_12 != 3) {
            func_ov015_022647f4(entry, placement->unk4_12);
        }
        placement++;
        entry++;
        count++;
    }
    func_02013834();
    flags = func_020180f8();
    if ((flags & 1) && work->unk1494_0 == 0) {
        func_ov015_02263ca4(entry, 6, 0x1ab000, 0x147000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 2) && work->unk1494_0 == 0) {
        func_ov015_02263ca4(entry, 7, 0x1cf000, 0x28000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 4) && work->unk1494_0 == 1) {
        func_ov015_02263ca4(entry, 8, 0x31000, 0x2f000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 8) && work->unk1494_0 == 0) {
        func_ov015_02263ca4(entry, 9, 0x109000, 0x51000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x10) && work->unk1494_0 == 1) {
        func_ov015_02263ca4(entry, 10, 0x7c000, 0x126000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x20) && work->unk1494_0 == 1) {
        func_ov015_02263ca4(entry, 11, 0xf5000, 0x1d6000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x40) && work->unk1494_0 == 1) {
        func_ov015_02263ca4(entry, 11, 0xf5000, 0x1d6000, 0x20, 0x20);
        entry++;
        count++;
    }
    if (func_02019a88()->unk494_4) {
        switch (work->unk1494_0) {
        case 0:
            func_ov015_02263ca4(entry, 3, 0xa1000, 0x11e000, 0x20, 0x20);
            entry++;
            count++;
            break;
        case 1:
            func_ov015_02263ca4(entry, 3, 0x100000, 0x100000, 0x20, 0x20);
            entry++;
            count++;
            break;
        }
    }
    if ((flags & 0x80) && work->unk1494_0 == 0) {
        func_ov015_02263ca4(entry, 4, 0x17b000, 0x14a000, 0x20, 0x20);
        entry++;
        count++;
    }
    if ((flags & 0x100) && work->unk1494_0 == 0) {
        func_ov015_02263ca4(entry, 4, 0x89000, 0x6f000, 0x20, 0x20);
        count++;
    }
    work->unk1490 = count;
    work->unk1491 = count;
    func_ov015_02262eb4();
    return 1;
}
