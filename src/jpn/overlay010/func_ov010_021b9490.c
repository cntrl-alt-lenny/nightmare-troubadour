typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov010_021bd7a0;
extern int (*data_ov010_021bd540[])(void);

int func_ov010_021b9490(void) {
    if (data_ov010_021bd540[data_ov010_021bd7a0.step] != 0) {
        if (data_ov010_021bd540[data_ov010_021bd7a0.step]() != 0) {
            data_ov010_021bd7a0.step++;
            data_ov010_021bd7a0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
