#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019880(void);
extern int func_02018fa4(int a);
extern unsigned int func_02018910(void);

int func_02018ed0(int a) {
    int level;
    int diff;

    func_02019880();
    level = func_02018fa4(a);
    diff = func_02018910();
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
