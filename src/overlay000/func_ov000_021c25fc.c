typedef unsigned int u32;

typedef struct {
    char pad0[0x18];
    u32 unk18_0 : 9;
    u32 unk18_9 : 2;
    u32 unk18_11 : 21;
    char pad1c[0x18];
    u32 unk34_0 : 8;
    u32 unk34_8 : 5;
    u32 unk34_13 : 5;
    u32 unk34_18 : 14;
} Ov000State;

extern Ov000State data_ov000_0225d1d4;
extern void func_ov000_021bfeb0(int, int, int);

int func_ov000_021c25fc(void) {
    func_ov000_021bfeb0(data_ov000_0225d1d4.unk34_0, data_ov000_0225d1d4.unk34_8,
                        data_ov000_0225d1d4.unk34_13);
    return 1;
}
