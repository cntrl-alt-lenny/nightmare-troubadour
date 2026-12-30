#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
int func_020191d8(int id) {
    return func_02019a88()->entries[id - 1].unkc < 0;
}
