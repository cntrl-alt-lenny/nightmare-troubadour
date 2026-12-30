typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x54];
    void *unk54;
    int *unk58;
    char pad5c[0x58];
    int unkb4;
    char padb8[0x24];
} Model;

typedef struct {
    Model unk0;
    int unkdc;
    u16 unke0;
    u16 unke2;
    u32 unke4 : 8;
    u32 unke5 : 8;
    u32 unke6 : 8;
    u32 unke7_0 : 1;
    u32 unke7_1 : 1;
} UnkEntry;

extern int func_ov000_021bdad8(int id, int *out);
extern void func_ov000_021bda5c(int id);
extern void func_ov000_021ba074(Model *model, int *res);
/* The next four pass their arguments on to their callees. */
extern void func_ov000_021bb5c0(Model *model, int x, int y);
extern void func_ov000_021bb670(Model *model, int x, int y);
extern void func_ov000_021bb5d8(Model *model, int value);
extern void func_ov000_021bb6b4(Model *model, unsigned int value);
extern void func_ov000_021bb628(Model *model, int x, int y, int z, int w);
extern void func_0203abf4(void *obj, int value);

int func_ov001_022604f0(UnkEntry *entry, int step) {
    int x;
    int y;

    switch (step) {
    case 1:
        func_ov000_021bdad8(entry->unke0, &entry->unkdc);
        break;
    case 2:
        if (entry->unke2 != 0) {
            func_ov000_021bda5c(entry->unke2);
        }
        entry->unke2 = entry->unke0;
        break;
    case 3:
        x = entry->unke5;
        y = entry->unke6;
        func_ov000_021ba074(&entry->unk0, (int *)entry->unkdc);
        func_ov000_021bb5c0(&entry->unk0, 0x12000, 0x18000);
        func_ov000_021bb670(&entry->unk0, x << 12, y << 12);
        func_ov000_021bb5d8(&entry->unk0, 1);
        func_ov000_021bb628(&entry->unk0, 0, 0, 0x20000, 0x20000);
        if (entry->unke7_0) {
            func_0203abf4(entry->unk0.unk54, 0x4210);
        } else {
            func_0203abf4(entry->unk0.unk54, 0x7fff);
        }
        if (!entry->unke7_1) {
            func_ov000_021bb6b4(&entry->unk0, 0);
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
