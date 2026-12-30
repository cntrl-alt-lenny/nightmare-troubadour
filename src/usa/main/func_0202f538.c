#include "../game/sound_load.h"
extern int data_021aa6e0;
extern char data_021a9ecc[];
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void func_0202f4cc(SoundBlock *block);

void func_0202f538(SoundBlock *block) {
    data_021aa6e0 = 1;
    OS_LockMutex(data_021a9ecc);
    func_0202f4cc(block);
    OS_UnlockMutex(data_021a9ecc);
    data_021aa6e0 = 0;
}
