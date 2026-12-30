typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

typedef struct {
    Entry unk0[0x424];
    Entry unk1090[0x6e];
    Entry unk1248[0x6e];
    Entry unk1400[0x1e];
    Entry unk1478[0x1e];
    Entry unk14F0[7];
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

Entry *func_ov000_021bc934(int id) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    switch (id) {
    case 0:
        return state->unk0;
    case 1:
        return state->unk1090;
    case 2:
        return state->unk1400;
    case 4:
        return state->unk14F0;
    }
    return 0;
}
