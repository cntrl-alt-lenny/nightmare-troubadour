#include "../game/sound_load.h"
extern int data_021aa5e0;
extern char data_021a9dcc[];
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void func_0202f48c(SoundBlock *block);

void func_0202f4f8(SoundBlock *block) {
    data_021aa5e0 = 1;
    OS_LockMutex(data_021a9dcc);
    func_0202f48c(block);
    OS_UnlockMutex(data_021a9dcc);
    data_021aa5e0 = 0;
}
