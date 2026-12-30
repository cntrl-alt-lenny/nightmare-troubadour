typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov020_02282ac8;
extern int (*data_ov020_0227e778[])(void);

int func_ov020_022563c8(void) {
    if (data_ov020_0227e778[data_ov020_02282ac8.step] != 0) {
        if (data_ov020_0227e778[data_ov020_02282ac8.step]() != 0) {
            data_ov020_02282ac8.step++;
            data_ov020_02282ac8.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
