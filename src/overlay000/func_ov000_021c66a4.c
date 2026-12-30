typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
} Struct_02096fa8;

typedef struct {
    char pad0[0x68];
    int unk68;
    char pad6c[0x5c];
    char unkc8[0x36c];
} Struct_ov000_0225dcc4;

extern Struct_02096fa8 data_02096fa8;
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;

extern void func_ov000_021c6e18(void);

int func_ov000_021c66a4(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int first;
    int last;
    int i;

    if (data_02096fa8.unk4_0 == 0) {
        for (i = 0; i < state->unk68; i++) {
            if (state->unkc8[i * 2] != 0 &&
                (u16)((u8)state->unkc8[i * 2 + 1] | ((u8)state->unkc8[i * 2] << 8)) != 0x8140) {
                break;
            }
        }
        first = i;
        for (i = state->unk68 - 1; i >= 0; i--) {
            if (state->unkc8[i * 2] != 0 &&
                (u16)((u8)state->unkc8[i * 2 + 1] | ((u8)state->unkc8[i * 2] << 8)) != 0x8140) {
                break;
            }
        }
        last = i;
        if (first <= last) {
            for (i = first; i <= last; i++) {
                if (state->unkc8[i * 2] == 0) {
                    state->unkc8[i * 2] = 0x81;
                    state->unkc8[i * 2 + 1] = 0x40;
                }
            }
            for (i = 0; i < state->unk68; i++) {
                if (i < last + 1 - first) {
                    state->unkc8[i * 2] = state->unkc8[(i + first) * 2];
                    state->unkc8[i * 2 + 1] = state->unkc8[(i + first) * 2 + 1];
                } else {
                    state->unkc8[i * 2] = 0;
                    state->unkc8[i * 2 + 1] = 0;
                }
            }
            func_ov000_021c6e18();
            return 1;
        }
    } else {
        for (i = 0; i < state->unk68; i++) {
            if (state->unkc8[i] != 0 && state->unkc8[i] != ' ') {
                break;
            }
        }
        first = i;
        for (i = state->unk68 - 1; i >= 0; i--) {
            if (state->unkc8[i] != 0 && state->unkc8[i] != ' ') {
                break;
            }
        }
        last = i;
        if (first <= last) {
            for (i = 0; i < state->unk68; i++) {
                if (i < last + 1 - first) {
                    state->unkc8[i] = state->unkc8[i + first];
                } else {
                    state->unkc8[i] = 0;
                }
            }
            func_ov000_021c6e18();
            return 1;
        }
    }
    return 0;
}
