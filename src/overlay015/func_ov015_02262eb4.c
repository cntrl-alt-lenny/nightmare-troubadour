typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int z;
} Vec3;

typedef struct {
    u8 pad0[4];
    int unk4;
    int unk8;
    u8 padC[0x14];
    u32 unk20;
} Ov015Entry;

typedef struct {
    u8 pad0[0xf7c];
    Ov015Entry unkF7C[36];
    u8 pad148C[4];
    u8 unk1490;
    u8 unk1491;
    u8 pad1492[0x46];
    int unk14D8;
} Ov015Work;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
} Ov015State;

extern Ov015Work data_ov015_0226a4a8;
extern Ov015Entry data_ov015_0226b424[];
extern Ov015State data_ov015_0226b4a8;
extern int func_02018b28(int arg0);
extern void func_0201814c(void);
extern int func_02018e7c(int id);
extern void func_ov015_022630c0(Vec3 *positions, int count);
extern void func_02018e18(int id, int x, int y);
extern void func_02018dc4(int id, int *x, int *y);
extern void func_ov015_02263ca4(Ov015Entry *entry, int type, int x, int y, int width, int height);
extern void func_ov015_02264840(Ov015Entry *entry, u32 value);
extern int func_020190ac(int id);
extern void func_ov015_0226481c(Ov015Entry *entry, u32 value);
extern int func_02018200(void);
extern int rand(void);

void func_ov015_02262eb4(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    Ov015Entry *entries = data_ov015_0226b424;
    Ov015Entry *entry;
    Vec3 positions[16];
    int i;
    int x;
    int y;
    int count;

    func_02018b28(0);
    i = 0;
    if (i < data_ov015_0226b4a8.unk490) {
        do {
            int entryY = entries[i].unk8;
            int entryX = entries[i].unk4;

            positions[i].x = entryX;
            positions[i].y = entryY;
            positions[i].z = 0;
            i++;
        } while (i < work->unk1490);
    }
    if (work->unk14D8 == 0) {
        func_0201814c();
    }
    entry = &work->unkF7C[work->unk1491];
    for (i = 1; i < 0x29; i++) {
        if (func_02018e7c(i)) {
            if (work->unk14D8 == 0) {
                count = work->unk1490;
                func_ov015_022630c0(positions, count);
                func_02018e18(i, positions[count].x, positions[count].y);
            }
            func_02018dc4(i, &x, &y);
            func_ov015_02263ca4(entry, 0, x, y, 0x20, 0x20);
            func_ov015_02264840(entry, i);
            if (func_020190ac(i)) {
                func_ov015_0226481c(entry, 1);
            }
            entry++;
            work->unk1490++;
        }
    }
    if (func_02018200() > rand() * 100 / 32768) {
        count = work->unk1490;
        func_ov015_022630c0(positions, count);
        func_ov015_02263ca4(entry, 5, positions[count].x, positions[count].y, 0x20, 0x20);
        func_ov015_02264840(entry, 0x2b);
        work->unk1490++;
    }
}
