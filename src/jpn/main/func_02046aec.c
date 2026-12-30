#include "../game/system_start.h"

extern void func_020468cc(void);

int func_02046aec(unsigned int lockId, OSLockWord *lock, void (*callback)(void), int disableFiq) {
    int result = OSi_DoTryLockByWord(lockId, lock, callback, disableFiq);

    if (result <= 0) {
        return result;
    }
    do {
        func_020468cc();
        result = OSi_DoTryLockByWord(lockId, lock, callback, disableFiq);
    } while (result > 0);
    return result;
}
