#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;


extern Main_02019a88 *func_02019880(void);
int func_02018734(int a) {
    func_02019880(); /* the result is not used */
    if (a > 0 && a < 0x31 && a != 0x10 && a != 0x12) return 1;
    return 0;
}
