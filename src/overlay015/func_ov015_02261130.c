typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x48c];
    u32 unk48C_0 : 25;
    u32 unk48C_25 : 1;
} Ov015State;

typedef struct {
    u8 pad0[0x1448];
    int unk1448;
    int unk144C;
    u8 pad1450[8];
    int unk1458;
    int unk145C;
    u8 pad1460[0x5c];
    u8 unk14BC;
    u8 pad14BD[3];
    int unk14C0;
    int unk14C4;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;

void func_ov015_02261130(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int time;
    int x;
    int y;

    if (!data_ov015_0226b4a8.unk48C_25) {
        return;
    }
    time = work->unk14BC;
    x = work->unk1458 - 0x94000;
    y = work->unk145C - 0x51000;
    time -= 4;
    if (time < 0) {
        time = 0;
    }
    work->unk1448 = x - work->unk14C0 * time / 255;
    work->unk144C = y - work->unk14C4 * time / 255;
    work->unk14BC = time;
}
