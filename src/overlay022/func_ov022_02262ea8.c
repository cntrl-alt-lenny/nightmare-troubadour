typedef struct {
    char pad0[0x1f8];
    int unk1f8;
    char pad1fc[4];
    int unk200;
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;

int func_ov022_02262ea8(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    if (scene->unk1f8 != 0 && scene->unk200 == 3) {
        return 1;
    }
    return 0;
}
