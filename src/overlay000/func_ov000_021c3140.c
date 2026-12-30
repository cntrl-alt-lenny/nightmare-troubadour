typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x10];
    u32 unk10_0 : 24;
    u32 unk10_24 : 6;
    u32 unk10_30 : 2;
    u16 unk14;
    u16 unk16;
} Struct_020192dc;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

extern Struct_020192dc *func_020192dc(void);
extern void func_02027d90(int arg0);
extern void func_020274ec(int arg0, int arg1);
extern void func_02027538(int arg0, int arg1);
extern void func_0200761c(int arg0, int arg1);
extern void func_02007690(int arg0, int arg1);
extern void func_02027bd4(void);
extern void func_02018780(int arg0);

int func_ov000_021c3140(void) {
    int slot = func_020192dc()->unk10_24;
    int id;
    int other;

    func_02027d90(data_02096fa8.unk4_0);
    func_020274ec(func_020192dc()->unk14, 1);
    func_02027538(func_020192dc()->unk16, 1);
    id = func_020192dc()->unk16;
    other = func_020192dc()->unk14;
    switch (id) {
    case 0x10f7:
    case 0x1386:
    case 0x1387:
    case 0x1388:
        func_0200761c(slot, id);
        func_02007690(slot, other);
        break;
    }
    func_02027bd4();
    func_02018780(slot);
    return 1;
}
