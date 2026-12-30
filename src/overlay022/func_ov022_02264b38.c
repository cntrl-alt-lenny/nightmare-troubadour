typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    char pad8[0x5f8];
    u8 unk600;
} Struct_02096fa8;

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

extern Struct_02096fa8 data_02096fa8;
extern UnkOv022_02267e44 data_ov022_02267e44;

int func_ov022_02264b38(int row) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    if (row == 0) {
        return data_02096fa8.unk600;
    }
    if (row == 1) {
        return data_02096fa8.unk4_0;
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].unk0;
    }
    return data_02096fa8.unk4_0;
}
