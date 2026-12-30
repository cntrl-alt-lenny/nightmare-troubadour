typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov010_021bd9c0;
extern int (*data_ov010_021bd760[])(void);

int func_ov010_021b9670(void) {
    if (data_ov010_021bd760[data_ov010_021bd9c0.step] != 0) {
        if (data_ov010_021bd760[data_ov010_021bd9c0.step]() != 0) {
            data_ov010_021bd9c0.step++;
            data_ov010_021bd9c0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
