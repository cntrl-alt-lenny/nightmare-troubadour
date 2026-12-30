#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_020198c8(void);
extern int func_02018fec(int a);
extern unsigned int func_02018958(void);

int func_02018f18(int a) {
    int level;
    int diff;

    func_020198c8();
    level = func_02018fec(a);
    diff = func_02018958();
    if (level == 0) {
        return 0;
    }
    diff = level - diff;
    if (diff <= -5) {
        return 1;
    }
    if (diff <= -3) {
        return 2;
    }
    if (diff <= 2) {
        return 3;
    }
    if (diff <= 4) {
        return 4;
    }
    return 5;
}
