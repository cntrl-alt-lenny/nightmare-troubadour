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
extern char *func_ov000_021c408c(int);
extern void func_ov000_021c0da0(char *);

int func_ov000_021c2e74(int *args) {
    func_ov000_021c0da0(func_ov000_021c408c(args[1]));
    data_ov000_0225d1d4.unk18_9 = args[2];
    return 1;
}
