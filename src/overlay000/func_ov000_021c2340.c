typedef struct {
    char pad0[0x28];
    int unk28;
} Struct_ov000_0225d1d4;

extern Struct_ov000_0225d1d4 data_ov000_0225d1d4;
extern int func_ov015_022615ac(int a, int b);

int func_ov000_021c2340(int *args) {
    data_ov000_0225d1d4.unk28 = func_ov015_022615ac(args[1], args[2]);
    return 1;
}
