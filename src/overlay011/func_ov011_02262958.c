typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xcc];
    u32 unkcc;
    u32 unkd0;
    u8 padd4[8];
} UnkStruct;

typedef struct {
    UnkStruct unk0[25];
    void *unk157c;
    void *unk1580;
    u16 unk1584;
    u16 unk1586;
    u8 unk1588;
    u8 unk1589;
    u8 pad158a[2];
} Obj;

typedef struct {
    u8 pad0[0x9f0];
    u32 unk9f0_0 : 4;
    u32 unk9f0_4 : 12;
    u32 unk9f0_16 : 3;
    u32 unk9f0_19 : 13;
} Ov011_0227906c;

typedef struct {
    Obj unk0[4];
    u8 pad5630[0x73c0];
    u32 unkc9f0_0 : 4;
    u32 unkc9f0_4 : 12;
    u32 unkc9f0_16 : 3;
    u32 unkc9f0_19 : 13;
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 11;
    u32 unkc9f4_30 : 2;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern u16 func_ov011_02262fd0(void);
extern int func_ov000_021bc994(int id);
extern int func_ov000_021bcdf0(int id, int index);
extern int func_ov011_02263f34(Obj *obj, int step);
extern int func_ov011_0226401c(Obj *obj, int step);
extern int func_ov011_022636a0(Obj *obj, int step);
extern void func_ov000_021bb68c(UnkStruct *self, u32 value);
extern void func_ov011_02262cfc(Obj *obj, int value);
extern void func_ov011_02263c94(Obj *obj, int all);

void func_ov011_02262958(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int i;
    int start;
    int id;
    int row;
    int j;
    int step;
    int flags;
    int shift;
    int done;
    Obj *obj;
    int count;
    int first;

    step = data_ov011_0227906c.unk9f0_0;
    if (step <= 0) {
        return;
    }
    start = func_ov011_02262fd0();
    id = work->unkc9f4_16 - 1;
    count = func_ov000_021bc994(id) > 4 ? 4 : func_ov000_021bc994(id);
    done = 0;
    first = start % 4;
    row = first;
    work->unkc9f0_16 = first;
    if (func_ov000_021bc994(id) - start > 0 && func_ov000_021bc994(id) - start < 4) {
        count = func_ov000_021bc994(id) - start;
    }
    for (i = 0; i < count; i++) {
        int index;
        int mode;

        obj = &work->unk0[row];
        shift = 0;
        flags = 0;
        index = start + i;
        obj->unk1584 = func_ov000_021bcdf0(id, index);
        obj->unk0[0].unkcc = obj->unk1584 | (u16)index << 16;
        mode = work->unkc9f4_30;
        if (mode != 0 || obj->unk1584 != obj->unk1586) {
            switch (mode) {
            case 0:
            case 1:
                flags |= func_ov011_02263f34(obj, step);
                flags |= func_ov011_0226401c(obj, step) << 1;
                shift += 2;
            case 2:
                flags |= func_ov011_022636a0(obj, step) << shift++;
                break;
            }
            if (flags == (1 << shift) - 1) {
                obj->unk1586 = obj->unk1584;
                for (j = 0; j < 25; j++) {
                    func_ov000_021bb68c(&obj->unk0[j], 1);
                }
                done++;
            }
        } else {
            func_ov011_02262cfc(obj, 1);
            done++;
        }
        row = (row + 1) % 4;
    }
    if (done == count) {
        step = 0;
        for (i = 0; i < count; i++) {
            obj = &work->unk0[first];
            obj->unk1589 = i * 0x24;
            func_ov011_02263c94(obj, 0);
            first = (first + 1) % 4;
        }
        row = (start + count) % 4;
        for (; count < 4; count++) {
            func_ov011_02262cfc(&work->unk0[row], 0);
            row = (row + 1) % 4;
        }
        work->unkc9f4_30 = 0;
    } else {
        step++;
    }
    work->unkc9f0_0 = (u8)step;
}
