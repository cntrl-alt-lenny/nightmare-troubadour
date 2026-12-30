#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
int func_02018fd0(int id) {
    return func_02019880()->entries[id - 1].unkc < 0;
}
