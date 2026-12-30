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
    int unk14C0;
    int unk14C4;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;

void func_ov015_02261200(int value) {
    Ov015Work *work = &data_ov015_0226a4a8;

    data_ov015_0226b4a8.unk48C_25 = value;
    if (value != 0) {
        work->unk14BC = 0xff;
        work->unk14C0 = work->unk1458 - 0x94000 - work->unk1448;
        work->unk14C4 = work->unk145C - 0x51000 - work->unk144C;
    }
}
