typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa4];
    u16 unkA4;
} Ov015Scroll;

typedef struct {
    u8 pad0[0x14a4];
    u16 unk14A4;
} Ov015Work;

extern Ov015Work data_ov015_0226a4a8;
extern Ov015Scroll data_ov015_0226b8a8;
extern int func_02018ba4(void);

void func_ov015_0225ffd8(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    u16 value;
    int next;

    if (data_ov015_0226b8a8.unkA4 > func_02018ba4() << 8) {
        work->unk14A4 = func_02018ba4() << 8;
    }
    value = work->unk14A4;
    if (value >= func_02018ba4() << 8) {
        return;
    }
    if (value >= 0xff00) {
        return;
    }
    next = value + 0x80;
    if (next > 0xff00) {
        next = 0xff00;
    }
    work->unk14A4 = next;
}
