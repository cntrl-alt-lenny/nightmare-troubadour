typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov005_021be4a0;
extern int (*data_ov005_021bdfe0[])(void);

int func_ov005_021b94bc(void) {
    if (data_ov005_021bdfe0[data_ov005_021be4a0.step] != 0) {
        if (data_ov005_021bdfe0[data_ov005_021be4a0.step]() != 0) {
            data_ov005_021be4a0.step++;
            data_ov005_021be4a0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
