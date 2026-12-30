#include <nitro/shared_work.h>

extern unsigned int data_02092138;
extern unsigned int func_02047f00(void);
extern int OS_IsRunOnEmulator(void);
extern int func_02047ecc(void);

unsigned int func_02047fd4(void) {
    if (data_02092138 == 0xffffffff) {
        unsigned int type = func_02047f00();

        if (OS_IsRunOnEmulator()) {
            type |= 0x10000000;
        } else if (func_02047ecc()) {
            type |= 0x40000000;
        } else if (type & 0x1000000) {
            type |= 0x20000000;
        } else {
            type |= 0x80000000;
        }
        data_02092138 = type | CONSOLE_TYPE_BITS;
    }
    return data_02092138;
}
