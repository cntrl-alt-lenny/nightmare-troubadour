typedef struct {
    char pad0[0x34];
    void (*unk34)(unsigned short *);
} Struct_ov002_0225edb4;

extern Struct_ov002_0225edb4 data_ov002_02275dd4[];

extern void func_ov000_021b6a74(int, int, int);
extern void func_ov000_021b6524(int, int, int);
extern void func_ov000_021b6570(int, int, int);
extern void func_ov000_021b6b60(void (*value)(unsigned short *));

void func_ov002_02275bb4(void)
{
    func_ov000_021b6a74(0, 0xa000, 0x10000);
    func_ov000_021b6524(0, -0xb18d, 0xda000);
    func_ov000_021b6570(0, 0, 0);
    func_ov000_021b6b60(data_ov002_02275dd4[0].unk34);
}
