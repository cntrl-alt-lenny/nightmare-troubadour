typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov003_021b92f4;
extern int (*data_ov003_021b7a74[])(void);

int func_ov003_021b719c(void) {
    if (data_ov003_021b7a74[data_ov003_021b92f4.step] != 0) {
        if (data_ov003_021b7a74[data_ov003_021b92f4.step]() != 0) {
            data_ov003_021b92f4.step++;
            data_ov003_021b92f4.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
