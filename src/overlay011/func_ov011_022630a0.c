typedef struct {
    char pad0[0x9f0];
    unsigned int unk9f0_0 : 8;
    unsigned int unk9f0_8 : 4;
    unsigned int unk9f0_12 : 20;
} Work;

extern Work data_ov011_0227906c;
extern void func_ov011_02262fac(int value);

void func_ov011_022630a0(void)
{
    data_ov011_0227906c.unk9f0_8 = 1;
    func_ov011_02262fac(0);
}
