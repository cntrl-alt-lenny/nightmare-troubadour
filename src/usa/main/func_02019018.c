#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
int func_02019018(int id) {
    return func_020198c8()->entries[id - 1].unkc < 0;
}
