typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov005_021c0820;
extern int (*data_ov005_021c0300[])(void);

int func_ov005_021bb73c(void) {
    if (data_ov005_021c0300[data_ov005_021c0820.step] != 0) {
        if (data_ov005_021c0300[data_ov005_021c0820.step]() != 0) {
            data_ov005_021c0820.step++;
            data_ov005_021c0820.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
