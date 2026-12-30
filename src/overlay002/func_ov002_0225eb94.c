typedef struct {
    char pad0[0x34];
    void (*unk34)(unsigned short *);
} Struct_ov002_0225edb4;

extern Struct_ov002_0225edb4 data_ov002_0225edb4[];

extern void func_ov000_021b8b20(int, int, int);
extern void func_ov000_021b85d0(int, int, int);
extern void func_ov000_021b861c(int, int, int);
extern void func_ov000_021b8c0c(void (*value)(unsigned short *));

void func_ov002_0225eb94(void)
{
    func_ov000_021b8b20(0, 0xa000, 0x10000);
    func_ov000_021b85d0(0, -0xb18d, 0xda000);
    func_ov000_021b861c(0, 0, 0);
    func_ov000_021b8c0c(data_ov002_0225edb4[0].unk34);
}
