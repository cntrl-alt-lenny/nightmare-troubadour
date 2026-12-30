typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 unk0;
    char unk1[0x17];
    u32 unk18;
    int unk1c;
    char pad20[0xe0];
} UnkOv022Entry;

typedef struct {
    char pad0[0x204];
    int unk204;
    UnkOv022Entry unk208[15];
    int unk1108;
    int unk110c[30];
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern char data_020975a9[];
extern char *GameText_Get(int id);
extern char *func_02012c24(int index);

char *func_ov022_02264b94(int row) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    if (row == 0) {
        return data_020975a9;
    }
    if (row == 1) {
        return GameText_Get(0x65);
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].unk1;
    }
    if (row - scene->unk204 < scene->unk1108) {
        return func_02012c24(scene->unk110c[row - scene->unk204]);
    }
    return 0;
}
