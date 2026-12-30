#include <nitro/shared_work.h>
#include "game/types.h"

extern ExceptionHandler data_021b0f70;
extern ExceptionHandler data_021b0f68;
extern unsigned int func_02047fd4(void);
extern void func_02048a9c(void);

void func_02048c20(void) {
    ExceptionArea *area = DTCM_EXCEPTION_AREA;

    if ((u32)EXCEPTION_HANDLER >= EXCEPTION_HANDLER_MIN && (u32)EXCEPTION_HANDLER < EXCEPTION_HANDLER_LIMIT) {
        data_021b0f70 = EXCEPTION_HANDLER;
    } else {
        data_021b0f70 = 0;
    }
    if (data_021b0f70 == 0 || (func_02047fd4() & 0x40000000) == 0) {
        EXCEPTION_HANDLER = func_02048a9c;
        area->handler = func_02048a9c;
    }
    data_021b0f68 = 0;
}
