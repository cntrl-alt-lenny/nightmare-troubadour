typedef struct {
    char pad0[0x9ec];
    unsigned int unk9ec_0 : 16;
    unsigned int unk9ec_16 : 4;
    unsigned int unk9ec_20 : 8;
    unsigned int unk9ec_28 : 4;
} Work;

typedef struct {
    char pad0[0xc9ec];
    unsigned int unkc9ec_0 : 16;
    unsigned int unkc9ec_16 : 4;
    unsigned int unkc9ec_20 : 8;
    unsigned int unkc9ec_28 : 4;
} Ov011_0226d06c;

extern Work data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_02260610(void);
extern void func_ov011_02260648(void);

int func_ov011_0226059c(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    if (data_ov011_0227906c.unk9ec_16 == 0) {
        func_ov011_02260648();
        return 1;
    }
    if (work->unkc9ec_16 != 2) {
        return 0;
    }
    func_ov011_02260610();
    return 1;
}
