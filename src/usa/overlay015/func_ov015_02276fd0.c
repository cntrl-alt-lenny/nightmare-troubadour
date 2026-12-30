#include "../game/ov015_shared.h"

extern unsigned char func_020189e4(void);

void func_ov015_02276fd0(void) {
    Ov015Work *work = &data_ov015_02281348;
    u16 value;
    int next;

    if (data_ov015_02282748.unkA4 > func_020189e4() << 8) {
        work->unk14A4 = func_020189e4() << 8;
    }
    value = work->unk14A4;
    if (value >= func_020189e4() << 8) {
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
