#include "../game/system_start.h"

struct OSLockWord;

int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void)) {
    return OSi_DoUnlockByWord(id, lock, callback, 0x0);
}
