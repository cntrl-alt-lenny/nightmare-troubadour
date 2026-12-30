typedef struct {
    char pad0[0x13e];
    unsigned short unk13e;
    int unk140_0 : 4;
    unsigned int unk140_4 : 3;
    unsigned int unk140_7 : 1;
} Unk0225a6fc;

extern Unk0225a6fc data_ov000_0225a6fc;
extern void func_ov000_021b8220(void);
extern void func_ov000_021b88e8(Unk0225a6fc *arg0);
extern void func_ov000_021b8738(Unk0225a6fc *arg0);

void func_ov000_021b81f4(void) {
    func_ov000_021b8220();
    func_ov000_021b88e8(&data_ov000_0225a6fc);
    func_ov000_021b8738(&data_ov000_0225a6fc);
}
