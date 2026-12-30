typedef struct {
    char pad0[0x448];
    int unk448;
    int unk44C;
} Ov015State;

typedef struct {
    char pad0[0x1448];
    int unk1448;
    int unk144C;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;

int func_ov015_02264688(int *x, int *y) {
    Ov015Work *work = &data_ov015_0226a4a8;

    if (*x < data_ov015_0226b4a8.unk448) {
        *x = work->unk1448;
    } else if (*x > work->unk1448 + 0xff000) {
        *x = work->unk1448 + 0xff000;
    }
    if (*y < work->unk144C) {
        *y = work->unk144C;
    } else if (*y > work->unk144C + 0xbf000) {
        *y = work->unk144C + 0xbf000;
    }
    return 0;
}
