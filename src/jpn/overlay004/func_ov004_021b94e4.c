typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov004_021bc9a0;
extern int (*data_ov004_021bbae0[])(void);

int func_ov004_021b94e4(void) {
    if (data_ov004_021bbae0[data_ov004_021bc9a0.step] != 0) {
        if (data_ov004_021bbae0[data_ov004_021bc9a0.step]() != 0) {
            data_ov004_021bc9a0.step++;
            data_ov004_021bc9a0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
