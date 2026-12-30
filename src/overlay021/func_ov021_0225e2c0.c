typedef struct {
    int step;
    int unk4;
    int unk8;
} Ov021SceneState;

extern Ov021SceneState data_ov021_022622e0;
extern int (*data_ov021_022620e8[])(void);

int func_ov021_0225e2c0(void) {
    if (data_ov021_022620e8[data_ov021_022622e0.step] != 0) {
        if (data_ov021_022620e8[data_ov021_022622e0.step]() != 0) {
            data_ov021_022622e0.step++;
            data_ov021_022622e0.unk4 = 0;
            data_ov021_022622e0.unk8 = 0;
        }
        return 0;
    }
    return 1;
}
