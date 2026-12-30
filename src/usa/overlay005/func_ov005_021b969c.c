typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov005_021be680;
extern int (*data_ov005_021be1c0[])(void);

int func_ov005_021b969c(void) {
    if (data_ov005_021be1c0[data_ov005_021be680.step] != 0) {
        if (data_ov005_021be1c0[data_ov005_021be680.step]() != 0) {
            data_ov005_021be680.step++;
            data_ov005_021be680.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
