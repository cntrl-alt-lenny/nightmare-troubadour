typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
} PaletteOverride;

typedef struct {
    char pad0[0xcd4];
    PaletteOverride unkcd4[8];
} Object;

int func_0200d65c(Object *object, int index, int address) {
    int i;

    for (i = 0; i < 8; i++) {
        if (object->unkcd4[i].unk4 < 0 || index == object->unkcd4[i].unk4) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    object->unkcd4[i].unk0 = address;
    object->unkcd4[i].unk4 = index;
    return 1;
}
