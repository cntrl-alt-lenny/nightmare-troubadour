#include "game/system_start.h"

extern void func_02047574(void);

int func_02047794(unsigned int lockId, OSLockWord *lock, void (*callback)(void), int disableFiq) {
    int result = OSi_DoTryLockByWord(lockId, lock, callback, disableFiq);

    if (result <= 0) {
        return result;
    }
    do {
        func_02047574();
        result = OSi_DoTryLockByWord(lockId, lock, callback, disableFiq);
    } while (result > 0);
    return result;
}
