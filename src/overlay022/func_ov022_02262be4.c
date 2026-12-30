typedef struct {
    char pad0[0x1f8];
    int unk1f8;
    int unk1fc;
    int unk200;
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;

int func_ov022_02262be4(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int choice;

    if (scene->unk1f8 == 0) {
        return 0;
    }
    choice = scene->unk1fc;
    switch (choice) {
    case 0:
    case 1:
    case 2:
        return (choice == scene->unk200) ? 1 : 0;
    case 3:
        return (scene->unk200 == 4) ? 1 : 0;
    case 4:
        return (scene->unk200 == 3) ? 1 : 0;
    }
    return 0;
}
