typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Entry;

typedef struct {
    char pad0[0x18];
    unsigned int unk18_0 : 29;
    unsigned int unk18_29 : 3;
    char pad1c[0x10];
    Entry unk2c;
    Entry unk34[8];
} Ov000Unk;

int func_ov000_021b7684(Ov000Unk *obj, int x, int y, Entry *cur) {
    int index = (obj->unk18_29 - 1) % 8u;
    int i;
    Entry *entries = obj->unk34;

    for (i = 0; i < 8; i++) {
        if (entries[index].unk0 != entries[index].unk4 && y == entries[index].unk6 + 1 &&
            x >= entries[index].unk0 && x <= entries[index].unk4 - 1) {
            int result = 8;

            if (x == entries[index].unk0) {
                result = 0xf;
            } else if (x == entries[index].unk4 - 1) {
                result = 0x10;
            } else if (x == cur->unk0) {
                result = 0xd;
            } else if (x == cur->unk4 - 1) {
                result = 0xe;
            }
            return result;
        }
        index = (index + 1) % 8;
    }
    return 0;
}
