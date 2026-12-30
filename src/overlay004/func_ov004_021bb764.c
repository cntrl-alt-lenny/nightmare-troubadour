typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov004_021bece0;
extern int (*data_ov004_021bde00[])(void);

int func_ov004_021bb764(void) {
    if (data_ov004_021bde00[data_ov004_021bece0.step] != 0) {
        if (data_ov004_021bde00[data_ov004_021bece0.step]() != 0) {
            data_ov004_021bece0.step++;
            data_ov004_021bece0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
