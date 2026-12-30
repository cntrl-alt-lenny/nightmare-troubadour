typedef struct {
    char pad0[0x9ec];
    unsigned int unk9ec_0 : 16;
    unsigned int unk9ec_16 : 4;
    unsigned int unk9ec_20 : 8;
    unsigned int unk9ec_28 : 4;
} Work;

extern Work data_ov011_0227906c;

extern void func_ov011_02262958(void);
extern void func_ov011_02261eb0(void);

void func_ov011_02261db4(void) {
    switch (data_ov011_0227906c.unk9ec_16) {
    case 0:
    case 1:
        func_ov011_02262958();
        break;
    case 2:
    case 3:
        func_ov011_02261eb0();
        break;
    }
}
