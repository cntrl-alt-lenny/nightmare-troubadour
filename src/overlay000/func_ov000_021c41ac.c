typedef struct {
    char pad0[0x3c];
    int unk3c;
    char pad40[0x2c];
    int unk6c;
    int unk70[22];
} Struct_ov000_0225dcc4;

extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern int (*data_ov000_0225a4a4[])(void);

int func_ov000_021c41ac(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;

    if (data_ov000_0225a4a4[state->unk3c] != 0) {
        if (data_ov000_0225a4a4[state->unk3c]()) {
            state->unk3c++;
        }
        return 0;
    }
    state->unk3c = 0;
    return 1;
}
