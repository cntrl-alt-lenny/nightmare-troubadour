#include <nitro/shared_work.h>

extern int PM_ForceToPowerOff(void);
extern void Cartridge_SendPxiWord(int a, int count);
extern void OS_HaltForever(void);

void func_02051fbc(void) {
    if ((KEYS_FROM_ARM7 & 0x8000) >> 15) {
        PM_ForceToPowerOff();
    }
    Cartridge_SendPxiWord(1, 1);
    OS_HaltForever();
}
