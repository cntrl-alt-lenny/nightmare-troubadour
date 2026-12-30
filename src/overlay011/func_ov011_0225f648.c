#include "game/ov011_work.h"

typedef struct {
    u8 pad0[0xbfe];
    u8 unkbfe;
    u8 padbff;
    u32 unkc00_0 : 16;
    u32 unkc00_16 : 1;
} Ov011_0227da00;

extern Ov011_0227da00 data_ov011_0227da00;

extern int func_ov000_021bc9f4(int unk0);

int func_ov011_0225f648(void) {
    Ov011Work *work = &data_ov011_0226c2e4;

    if (data_ov011_0227da00.unkc00_16 && data_ov011_0227da00.unkbfe != 0) {
        return 0;
    }
    if (func_ov000_021bc9f4(1) < 0x28) {
        return 0;
    }
    if (data_ov011_0226c2e4.unkd40 == 1 && work->unkd3c != func_ov000_021bc9f4(2)) {
        return 0;
    }
    return 1;
}
