typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov003_021bb394;
extern int (*data_ov003_021b9b14[])(void);

int func_ov003_021b923c(void) {
    if (data_ov003_021b9b14[data_ov003_021bb394.step] != 0) {
        if (data_ov003_021b9b14[data_ov003_021bb394.step]() != 0) {
            data_ov003_021bb394.step++;
            data_ov003_021bb394.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
