typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10;
} Unk_021c7a10;

typedef struct {
    char pad0[0x4c];
    int unk4c;
    char pad50[4];
    int unk54;
    char pad58[4];
    int unk5c;
    char pad60[0x46c];
    Unk_021c7a10 unk4cc;
} Struct_ov000_0225dcc4;

extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;

extern void func_ov000_021c7a10(Unk_021c7a10 *arg0, void *arg1, int x, int y, int arg4, int frame);

void func_ov000_021c4924(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int x = state->unk54 % 11 * 16 + 0x31;
    int y = state->unk54 / 11 * 16 + 0x28;
    int width = 15;
    int height = 15;
    int offset;
    int left;
    int top;
    int right;
    int bottom;

    if (state->unk5c != 3) {
        switch (state->unk54) {
        case 0:
        case 11:
        case 22:
            x = 0x22;
            width = 0x1c;
            height = 0xf;
            break;
        case 33:
        case 55:
            x = 0x22;
            width = 0x1c;
            height = 0x1f;
            break;
        }
    }
    offset = (state->unk4c >> 4) & 1;
    top = y - 3 + offset;
    left = x - 3 + offset;
    func_ov000_021c7a10(&state->unk4cc, (void *)2, left, top, 1, 12);
    bottom = y + height - 5 - offset;
    func_ov000_021c7a10(&state->unk4cc, (void *)2, left, bottom, 1, 13);
    right = x + width - 5 - offset;
    func_ov000_021c7a10(&state->unk4cc, (void *)2, right, top, 1, 14);
    func_ov000_021c7a10(&state->unk4cc, (void *)2, right, bottom, 1, 15);
}
