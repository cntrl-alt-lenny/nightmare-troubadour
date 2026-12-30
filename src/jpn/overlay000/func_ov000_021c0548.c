#include "../game/ov000_shared.h"

extern unsigned int func_02018920(int index);
extern int func_ov015_0227b108(int x, int y);
extern u8 func_ov015_02279c20(int row, int column);

int func_ov000_021c0548(void) {
    int area = func_02018920(0) - 1;
    int spot = func_ov015_02279c20(area, func_ov015_0227b108(data_ov015_02280108.unk458 >> 13, data_ov015_02280108.unk45C >> 13));
    int i = 1;

    while (area != data_ov000_021c57bc[i].unk0 || spot != data_ov000_021c57bc[i].unk1) {
        i++;
    }
    return i;
}
