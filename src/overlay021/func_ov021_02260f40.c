typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char pad0[0x58];
    int unk58;
    char pad5c[0x24];
    int unk80;
    char pad84[4];
    int unk88;
} Unk_ov021_022622e0;

extern Unk_ov021_022622e0 data_ov021_022622e0;

Point func_ov021_02260f40(int arg0) {
    Point pos;
    int scroll = data_ov021_022622e0.unk80;
    int row = (((scroll & 0x40) >> 6) ^ 1) ^ (arg0 & 1);

    pos.x = -(scroll & 0x3f) / 2 + arg0 * 32;
    pos.y = row * 27 + 0x71 - (data_ov021_022622e0.unk88 - 0x100);
    return pos;
}
