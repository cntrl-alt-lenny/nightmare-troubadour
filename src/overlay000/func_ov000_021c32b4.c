typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

extern void func_02027d90(int arg0);
extern void func_02027538(int arg0, int arg1);
extern void func_02007690(int arg0, int arg1);
extern void func_02027bd4(void);

int func_ov000_021c32b4(int *args) {
    func_02027d90(data_02096fa8.unk4_0);
    if (args[1] == 0x1386) {
        func_02007690(1, 0x1387);
        func_02007690(8, 0x1388);
    } else if (args[1] == 0x1387) {
        func_02007690(1, 0x1386);
        func_02007690(8, 0x1388);
    }
    func_02027538(args[1], 1);
    func_02027bd4();
    return 1;
}
