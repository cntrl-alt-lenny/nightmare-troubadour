typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1C_0 : 8;
    u32 unk1C_8 : 4;
    u32 unk1C_12 : 9;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u8 pad20[4];
} Ov015Entry;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
} Ov015State;

typedef struct {
    u8 pad0[0x14];
} Ov000Item;

typedef struct {
    u8 pad0[0xf00];
    Ov000Item unkF00;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Entry data_ov015_0226b424[];
extern Ov015Work data_ov015_0226a4a8;
extern Ov015Entry *func_ov015_022647a0(Ov015Entry *entries, int count);
extern u32 func_ov015_02264838(Ov015Entry *entry);
extern void func_ov015_0226481c(Ov015Entry *self, u32 value);
extern int func_0201345c(int id);
extern int *func_0201312c(int arg0);
extern void func_ov000_021c3e7c(int value);
extern void func_ov000_021b643c(Ov000Item *item);

void func_ov015_02261764(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    Ov015Entry *entry = func_ov015_022647a0(data_ov015_0226b424, data_ov015_0226b4a8.unk490);
    int value;
    int found;

    if (entry == 0) {
        return;
    }
    func_ov015_02264838(entry);
    value = 0;
    func_ov015_0226481c(entry, 1);
    found = *func_0201312c(func_0201345c(10));
    if (found != 0) {
        value = found;
    }
    func_ov000_021c3e7c(value);
    func_ov000_021b643c(&work->unkF00);
}
