#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;


extern Main_02019a88 *func_020198c8(void);
int func_0201877c(int a) {
    func_020198c8(); /* the result is not used */
    if (a > 0 && a < 0x31 && a != 0x10 && a != 0x12) return 1;
    return 0;
}
