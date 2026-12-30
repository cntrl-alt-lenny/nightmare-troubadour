#include "../game/ov011_shared.h"

typedef struct {
    char pad0[0xc2];
    u16 unkc2;
} Ov011_0227926c;

extern Ov011_0227926c data_ov011_0228decc;
extern int func_ov000_021ba7e8(int id);
extern int func_ov000_021b965c(int id);

void func_ov011_02279b2c(void)
{
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    int count = data_ov011_0228decc.unkc2;
    int total;

    switch (data_ov011_0228dccc.unk9ec_16) {
    case 0:
    case 1:
        func_ov000_021ba7e8(work->unkc9f4_16 - 1);
        if (work->unkc9ea == -1 || work->unkc9ea > count - 1) {
            work->unkc9ea = count - 1;
        }
        return;
    case 2:
    case 3:
        total = func_ov000_021b965c(work->unkc9f4_16 - 1);
        if (total == 0) {
            work->unkc9ea = -1;
            work->unkc9ec = 0;
            return;
        }
        if (work->unkc9ea == -1 || work->unkc9ec + work->unkc9ea * 8 >= total) {
            work->unkc9ea = (total - 1) / 8;
            work->unkc9ec = (total - 1) % 8;
        }
        return;
    }
}
