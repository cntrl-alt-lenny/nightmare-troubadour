typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xdc];
} Ov000Unk;

typedef struct {
    u8 pad0[0x1c];
} Object;

typedef struct {
    int unk0;
    Ov000Unk unk4;
    int unke0;
} Entry;

typedef struct {
    u8 pad0[0x183c];
    Ov000Unk unk183c;
    u8 pad1918[0x50];
    Object unk1968;
    Entry unk1984[3];
    int unk1c30;
} Ov011_02279a78;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
    u8 unk8;
} Work;

extern Ov011_02279a78 data_ov011_02279a78;

extern int func_ov011_0225ea50(void);
extern void func_ov000_021bb654(Ov000Unk *obj, int x, int y);
extern void func_ov011_0225f2c4(Ov000Unk *obj, int, int, int);
extern int func_ov000_021bb228(Ov000Unk *obj);
extern void func_ov000_021baff0(Object *obj, int index, int frame);
extern void func_ov000_021bafcc(Object *obj, int index, int active);

int func_ov011_02266150(Work *work) {
    Ov011_02279a78 *data = &data_ov011_02279a78;
    int selected = 0;
    Object *list;
    Entry *entry;
    Ov000Unk *obj;
    int x = work->unk0_7 << 12;
    int y = work->unk0_16 << 12;

    if (work->unk0_3 == 1 || work->unk8 == func_ov011_0225ea50()) {
        selected = 1;
    }
    if (work->unk8 == 3) {
        if (selected) {
            y += 0x1000;
        }
        obj = &data->unk183c;
        func_ov000_021bb654(obj, x, y);
        if (work->unk6 != selected) {
            work->unk6 = selected;
            func_ov011_0225f2c4(obj, 0, selected + 0x13, 0);
        }
        func_ov000_021bb228(obj);
    } else {
        list = &data->unk1968;
        entry = &data->unk1984[work->unk8];

        if (selected) {
            y += 0x1000;
        } else {
            func_ov000_021baff0(list, work->unk6, 0);
        }
        func_ov000_021bb654(&entry->unk4, x - 1, y);
        if (work->unk7 != 0xff) {
            func_ov000_021baff0(list, work->unk6, work->unk7);
        } else {
            int active = 0;

            if (selected) {
                active = 1;
            }
            func_ov000_021bafcc(list, work->unk6, active);
        }
    }
    return 0;
}
