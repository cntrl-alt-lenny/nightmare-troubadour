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

Point func_ov021_02260574(int arg0) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    Point pos;

    switch (arg0) {
    case 0:
        pos.x = 0x44;
        pos.y = 0x38;
        break;
    default:
        pos.x = 0xbc;
        pos.y = 0x50;
        break;
    }
    if (work->unk58 < 0) {
        pos.y += 0x38;
    }
    return pos;
}
