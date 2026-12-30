typedef unsigned char u8;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[0x18];
    int unk5c;
    int unk60;
    int unk64;
    char pad68[0x76];
    char unkDe[0x1a0 * 2];
} Struct_ov000_0225dcc4;

extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern char *data_ov000_0225a4b4[];
extern const u8 data_ov000_02257d70[];

int func_ov000_021c7500(int kanaKey) {
    Struct_ov000_0225dcc4 *keyboard = &data_ov000_0225dcc4;
    int count = 0;
    int code;
    int end;
    int result;
    const u8 *range;

    while (((const char *const *)data_ov000_0225a4b4)[kanaKey][count * 2] != 0) {
        keyboard->unkDe[count * 2] = ((const char *const *)data_ov000_0225a4b4)[kanaKey][count * 2];
        keyboard->unkDe[count * 2 + 1] = ((const char *const *)data_ov000_0225a4b4)[kanaKey][count * 2 + 1];
        count++;
    }
    range = &data_ov000_02257d70[kanaKey * 2];
    code = (range[0] << 8) + range[1];
    end = (range[2] << 8) + range[3];
    for (; code < end; code++) {
        int low = code & 0xff;

        if (low == 0x7f) {
            continue;
        }
        if (low < 0x40 || low >= 0xfd) {
            code += (u8)(0x40 - low) - 1;
            continue;
        }
        keyboard->unkDe[count * 2] = code >> 8;
        keyboard->unkDe[count * 2 + 1] = low;
        count++;
    }
    result = count;
    for (; count < sizeof(keyboard->unkDe) / 2; count++) {
        keyboard->unkDe[count * 2] = 0;
        keyboard->unkDe[count * 2 + 1] = 0;
    }
    return result;
}
