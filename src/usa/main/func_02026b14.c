#include "../game/runtime_data.h"

extern char *GameText_Get(int id);

char *func_02026b14(int a) {
    if (a == 0) {
        return gEmptyText;
    }
    return GameText_Get(a + 0x226);
}
