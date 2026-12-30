typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    int unk4;
    char pad8[0xe0];
} UnkOv022Deck;

typedef struct {
    u8 unk0;
    char unk1[0x17];
    UnkOv022Deck unk18;
} UnkOv022Entry;

typedef struct {
    char pad0[0x204];
    int unk204;
    UnkOv022Entry unk208[15];
    int unk1108;
    int unk110c[30];
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern int func_02012118(UnkOv022Deck *deck);
extern void *func_02012c3c(int index);
extern int func_02012b20(UnkOv022Deck *deck, void *id);

int func_ov022_02264a38(int row) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    UnkOv022Deck deck;

    if (row < 2) {
        return 100;
    }
    row -= 2;
    if (row < scene->unk204) {
        return func_02012118(&scene->unk208[row].unk18);
    }
    if (row - scene->unk204 < scene->unk1108) {
        func_02012b20(&deck, func_02012c3c(scene->unk110c[row - scene->unk204]));
        return func_02012118(&deck);
    }
    return 100;
}
