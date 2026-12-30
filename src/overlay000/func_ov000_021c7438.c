typedef struct {
    int unk0;
    unsigned int unk4_0 : 3;
    unsigned int unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[0x9a];
    char unkDe[2];
} Struct_ov000_0225dcc4;

extern Struct_02096fa8 data_02096fa8;
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern const char data_ov000_02257e70[];
extern const char data_ov000_02257dd4[];

extern char *GameText_Get(int id);

const char *func_ov000_021c7438(int page) {
    Struct_ov000_0225dcc4 *keyboard = &data_ov000_0225dcc4;

    if (data_02096fa8.unk4_0 == 0) {
        switch (page) {
        case 0:
            if (keyboard->unk40 == 1 || keyboard->unk40 == 2) {
                return data_ov000_02257e70;
            }
            return data_ov000_02257dd4;
        case 1:
            return GameText_Get(0xf7);
        case 2:
            return GameText_Get(0xf9);
        case 3:
            return keyboard->unkDe;
        }
    } else {
        return GameText_Get(page + 0xf7);
    }
    return 0;
}
