#include "game/thread_state.h"

int func_02048a10(void) {
    int i;

    for (i = 0; i < 16; i++) {
        if (gOsThreadInfo.threads[i] == 0) {
            return i;
        }
    }
    return -1;
}
