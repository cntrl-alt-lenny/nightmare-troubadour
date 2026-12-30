#include "game/sound_load.h"
extern int data_021ac2a0;
extern char data_021ab790[];
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void func_0202f9cc(SoundBlock *block);

void func_0202fa40(SoundBlock *block) {
    data_021ac2a0 = 1;
    OS_LockMutex(data_021ab790);
    func_0202f9cc(block);
    OS_UnlockMutex(data_021ab790);
    data_021ac2a0 = 0;
}
