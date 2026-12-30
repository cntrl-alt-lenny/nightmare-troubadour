#include <nitro/os_sync.h>
extern void *data_021ab724;
extern void (*data_021ab75c)(void *arg);
extern unsigned short data_021ac294;
extern unsigned short data_021ab708;
extern void func_0204867c(void);
extern int func_02030278(void);

void func_02030a18(void *arg) {
    int result;

    for (;;) {
        if (data_021ab708 & 4) {
            data_021ab708 &= ~4;
            func_0204867c();
        }
        result = func_02030278();
        data_021ac294 = result & 1;
        if (result != 0) {
            continue;
        }
        if (data_021ab75c != 0) {
            data_021ab75c(data_021ab724);
        }
        OS_SleepThread(0);
    }
}
