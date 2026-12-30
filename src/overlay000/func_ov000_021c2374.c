typedef struct {
    int unk0;
} Ov000Work;

extern Ov000Work data_ov000_0225d090;

extern int func_ov015_022658f0(void);

int func_ov000_021c2374(void) {
    if (data_ov000_0225d090.unk0) {
        return 1;
    }
    return func_ov015_022658f0() == 0;
}
