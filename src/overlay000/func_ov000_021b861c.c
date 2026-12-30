typedef struct {
    char pad0[0x3e];
    unsigned short unk3e;
} Unk0225a7fc;

typedef struct {
    char pad0[0x13e];
    unsigned short unk13e;
    int unk140_0 : 4;
    unsigned int unk140_4 : 3;
    unsigned int unk140_7 : 1;
} Unk0225a6fc;

extern Unk0225a7fc data_ov000_0225a7fc;
extern Unk0225a6fc data_ov000_0225a6fc;
extern void func_ov000_021b86fc(int arg0);
extern void func_ov000_021b8668(int arg0, int arg1, int arg2);
extern void func_ov000_021b88e8(Unk0225a6fc *arg0);

void func_ov000_021b861c(int arg0, int arg1, int arg2) {
    func_ov000_021b86fc(1);
    func_ov000_021b8668(arg0, arg1, arg2);
    data_ov000_0225a7fc.unk3e = 0;
    func_ov000_021b88e8(&data_ov000_0225a6fc);
}
