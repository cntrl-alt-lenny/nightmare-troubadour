typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1C_0 : 12;
    u32 unk1C_12 : 1;
    u8 pad20[4];
} Unk022647a0;

Unk022647a0 *func_ov015_022647a0(Unk022647a0 *entries, int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (entries[i].unk1C_12) {
            return &entries[i];
        }
    }
    return 0;
}
