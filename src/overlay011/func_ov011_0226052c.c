typedef struct {
    char pad0[0xc9ec];
    unsigned int unkc9ec_0 : 16;
    unsigned int unkc9ec_16 : 4;
    unsigned int unkc9ec_20 : 8;
    unsigned int unkc9ec_28 : 4;
} Ov011_0226d06c;

extern Ov011_0226d06c data_ov011_0226d06c;

extern int func_ov011_02262fe0(void);

int func_ov011_0226052c(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int result = 0;

    if (func_ov011_02262fe0() == 0) {
        int ready = work->unkc9ec_16 == 0 || work->unkc9ec_16 == 2;

        if (ready) {
            result = 1;
        }
    }
    return result;
}
