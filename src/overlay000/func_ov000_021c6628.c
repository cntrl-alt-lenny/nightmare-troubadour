typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    char pad0[0x3c];
    int unk3c;
    char pad40[0x2c];
    int unk6c;
    int unk70[22];
} Struct_ov000_0225dcc4;

extern Struct_02096fa8 data_02096fa8;
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;

int func_ov000_021c6628(int arg0) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int x;
    int i;

    if (data_02096fa8.unk4_0 == 0) {
        return (arg0 + 5) * 12 - state->unk6c / 2 + 0x40;
    }
    x = 0x7c - state->unk6c / 2;
    for (i = 0; i < arg0; i++) {
        x += state->unk70[i];
    }
    return x;
}
