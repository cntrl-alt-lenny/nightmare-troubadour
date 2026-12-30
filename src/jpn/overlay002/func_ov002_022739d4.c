typedef struct {
    char pad0[0x34];
    void (*unk34)(unsigned short *);
} Struct_ov002_0225edb4;

extern Struct_ov002_0225edb4 data_ov002_02273bf4[];

extern void func_ov000_021b6974(int, int, int);
extern void func_ov000_021b6424(int, int, int);
extern void func_ov000_021b6470(int, int, int);
extern void func_ov000_021b6a60(void (*value)(unsigned short *));

void func_ov002_022739d4(void)
{
    func_ov000_021b6974(0, 0xa000, 0x10000);
    func_ov000_021b6424(0, -0xb18d, 0xda000);
    func_ov000_021b6470(0, 0, 0);
    func_ov000_021b6a60(data_ov002_02273bf4[0].unk34);
}
