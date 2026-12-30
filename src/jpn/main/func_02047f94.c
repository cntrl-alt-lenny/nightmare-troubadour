#include <nitro/shared_work.h>

extern unsigned int data_020920d8;
extern unsigned int func_02047ec0(void);
extern int OS_IsRunOnEmulator(void);
extern int func_02047e8c(void);

unsigned int func_02047f94(void) {
    if (data_020920d8 == 0xffffffff) {
        unsigned int type = func_02047ec0();

        if (OS_IsRunOnEmulator()) {
            type |= 0x10000000;
        } else if (func_02047e8c()) {
            type |= 0x40000000;
        } else if (type & 0x1000000) {
            type |= 0x20000000;
        } else {
            type |= 0x80000000;
        }
        data_020920d8 = type | CONSOLE_TYPE_BITS;
    }
    return data_020920d8;
}
