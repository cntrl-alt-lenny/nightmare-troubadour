typedef struct {
    char pad0[0x9ec];
    unsigned int unk9ec_0 : 16;
    unsigned int unk9ec_16 : 4;
    unsigned int unk9ec_20 : 8;
    unsigned int unk9ec_28 : 4;
} Work;

extern Work data_ov011_0227906c;
extern void func_ov011_02261e0c(void);
extern void func_ov011_022648e0(int, int);

void func_ov011_02260610(void)
{
    func_ov011_02261e0c();
    data_ov011_0227906c.unk9ec_16 = 0;
    func_ov011_022648e0(1, 1);
}
