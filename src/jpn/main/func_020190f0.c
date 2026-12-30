#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_02018ad8(void);
extern unsigned int func_02018920(int index);

int func_020190f0(void) {
    int result = 0;

    switch (func_02018ad8()) {
    case 0:
    case 1:
        break;
    case 2:
        if (func_02019880()->unk494_8 == 0) {
            result = 7;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        if (func_02018920(0) == 2 && func_02019880()->unk494_8 == 0) {
            result = 9;
        }
        break;
    case 7:
        result = 8;
        break;
    case 9:
        result = 10;
        break;
    case 8:
    case 10:
        break;
    }
    return result;
}
