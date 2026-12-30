#include "../game/ov015_shared.h"

extern unsigned char func_0201899c(void);

void func_ov015_02274df0(void) {
    Ov015Work *work = &data_ov015_0227f108;
    u16 value;
    int next;

    if (data_ov015_02280508.unkA4 > func_0201899c() << 8) {
        work->unk14A4 = func_0201899c() << 8;
    }
    value = work->unk14A4;
    if (value >= func_0201899c() << 8) {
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
