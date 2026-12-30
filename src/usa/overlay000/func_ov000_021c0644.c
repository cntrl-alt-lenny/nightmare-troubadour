#include "../game/ov000_shared.h"

extern unsigned int func_02018968(int index);
extern int func_ov015_0227d2e8(int x, int y);
extern u8 func_ov015_0227be00(int row, int column);

int func_ov000_021c0644(void) {
    int area = func_02018968(0) - 1;
    int spot = func_ov015_0227be00(area, func_ov015_0227d2e8(data_ov015_02282348.unk458 >> 13, data_ov015_02282348.unk45C >> 13));
    int i = 1;

    while (area != data_ov000_021c58b8[i].unk0 || spot != data_ov000_021c58b8[i].unk1) {
        i++;
    }
    return i;
}
