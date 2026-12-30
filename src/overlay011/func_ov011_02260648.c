typedef struct {
    char pad0[0x9ec];
    unsigned int unk9ec_0 : 16;
    unsigned int unk9ec_16 : 4;
    unsigned int unk9ec_20 : 8;
    unsigned int unk9ec_28 : 4;
} Work;

typedef struct {
    char pad0[0xc9f4];
    unsigned int unkc9f4_0 : 16;
    unsigned int unkc9f4_16 : 3;
    unsigned int unkc9f4_19 : 13;
} Ov011_0226d06c;

extern Work data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_02262ca0(void);
extern void func_ov011_022630a0(void);
extern void func_ov000_021bb868(int index);
extern void func_ov011_0226472c(int index, int value);

void func_ov011_02260648(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int i;

    func_ov011_02262ca0();
    data_ov011_0227906c.unk9ec_16 = 2;
    func_ov011_022630a0();
    for (i = 0; i < 4; i++) {
        func_ov000_021bb868(i);
    }
    func_ov011_0226472c(work->unkc9f4_16, 1);
}
