typedef unsigned char u8;

typedef struct {
    u8 unk0;
    char pad1[0x1b];
    int unk1c;
    char pad20[0xe0];
} UnkOv022Entry;

typedef struct {
    char pad0[0x204];
    int unk204;
    UnkOv022Entry unk208[15];
    int unk1108;
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;

int func_ov022_02264ad4(int row) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    if (row == 0) {
        return 0;
    }
    if (row == 1) {
        return 4;
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].unk1c != 0 ? 2 : 1;
    }
    if (row - scene->unk204 < scene->unk1108) {
        return 3;
    }
    return 4;
}
