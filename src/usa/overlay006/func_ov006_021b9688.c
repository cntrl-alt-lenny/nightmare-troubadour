typedef struct {
    int step;
    int unk4;
} Ov003SceneState;

extern Ov003SceneState data_ov006_021be3a0;
extern int (*data_ov006_021bd020[])(void);

int func_ov006_021b9688(void) {
    if (data_ov006_021bd020[data_ov006_021be3a0.step] != 0) {
        if (data_ov006_021bd020[data_ov006_021be3a0.step]() != 0) {
            data_ov006_021be3a0.step++;
            data_ov006_021be3a0.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
