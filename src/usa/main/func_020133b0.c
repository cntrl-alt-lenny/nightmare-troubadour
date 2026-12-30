#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int rand(void);
extern int func_ov000_021c1e7c(int arg0, int arg1);

void func_020133b0(void) {
    Main_02019a88 *work = func_020198c8();
    Main_020192dc *event = &work->unk3c0;
    int row = 0;

    switch (work->unk4b0) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 10:
        row = 2;
        break;
    case 6:
        row = 4;
        break;
    case 5:
    case 7:
        row = 3;
        break;
    case 8:
    case 9:
        row = 5;
        break;
    }
    event->unk0 = func_ov000_021c1e7c(row, rand() * 10 / 32768 + 1);
}
