typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 materials[3];
} FusionRecipe;

extern FusionRecipe data_ov020_0227de44[];

FusionRecipe *func_ov020_02218f38(int key) {
    unsigned int i;

    for (i = 0; i < 0x44; i++) {
        if (data_ov020_0227de44[i].id == key) {
            return &data_ov020_0227de44[i];
        }
    }
    return 0;
}
