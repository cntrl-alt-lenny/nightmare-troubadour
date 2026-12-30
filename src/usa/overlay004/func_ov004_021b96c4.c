typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov004_021bcb80;
extern int (*data_ov004_021bbcc0[])(void);

int func_ov004_021b96c4(void) {
    if (data_ov004_021bbcc0[data_ov004_021bcb80.step] != 0) {
        if (data_ov004_021bbcc0[data_ov004_021bcb80.step]() != 0) {
            data_ov004_021bcb80.step++;
            data_ov004_021bcb80.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
