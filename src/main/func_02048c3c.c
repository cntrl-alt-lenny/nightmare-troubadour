#include <nitro/shared_work.h>

extern unsigned int data_020939f8;
extern unsigned int func_02048b68(void);
extern int OS_IsRunOnEmulator(void);
extern int func_02048b34(void);

unsigned int func_02048c3c(void) {
    if (data_020939f8 == 0xffffffff) {
        unsigned int type = func_02048b68();

        if (OS_IsRunOnEmulator()) {
            type |= 0x10000000;
        } else if (func_02048b34()) {
            type |= 0x40000000;
        } else if (type & 0x1000000) {
            type |= 0x20000000;
        } else {
            type |= 0x80000000;
        }
        data_020939f8 = type | CONSOLE_TYPE_BITS;
    }
    return data_020939f8;
}
