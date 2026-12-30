typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    char pad4[4];
    u8 unk8;
    u8 unk9;
} UnkStruct_02262444;

extern void func_ov016_02277318(int kind, int a, int b, int c);

int func_ov016_02277268(UnkStruct_02262444 *arg0) {
    int y;
    int selected = 0;
    int x;
    u8 *offset;

    x = arg0->unk0_7;
    y = arg0->unk0_16;
    if (arg0->unk0_3 == 1) {
        selected = 1;
    }
    offset = &arg0->unk9;
    if (selected) {
        if (*offset < 0x80) {
            *offset += 0x20;
        }
    } else {
        if (*offset != 0) {
            *offset -= 0x20;
        }
    }
    y -= *offset * 10 / 128;
    func_ov016_02277318(arg0->unk8, x, y, 0);
    if (selected) {
        func_ov016_02277318(4, x, y, 0);
    }
    return 0;
}
