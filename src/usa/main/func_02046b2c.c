#include "../game/system_start.h"

extern void func_0204690c(void);

int func_02046b2c(unsigned int lockId, OSLockWord *lock, void (*callback)(void), int disableFiq) {
    int result = OSi_DoTryLockByWord(lockId, lock, callback, disableFiq);

    if (result <= 0) {
        return result;
    }
    do {
        func_0204690c();
        result = OSi_DoTryLockByWord(lockId, lock, callback, disableFiq);
    } while (result > 0);
    return result;
}
