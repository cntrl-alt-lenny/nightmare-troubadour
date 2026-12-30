typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1C_0 : 12;
    u32 unk1C_12 : 1;
    u8 unk20;
    u8 pad21[3];
} Unk022647a0;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern Unk022647a0 data_ov015_0226b424[];

Unk022647a0 *func_ov015_02264738(int id) {
    Unk022647a0 *entries = data_ov015_0226b424;
    int i;

    for (i = 0; i < data_ov015_0226b4a8.unk490; i++) {
        if (id == entries[i].unk20) {
            return &entries[i];
        }
    }
    return 0;
}
