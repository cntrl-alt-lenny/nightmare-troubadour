#include <nitro/shared_work.h>
#include "game/types.h"

extern ExceptionHandler data_021b302c;
extern ExceptionHandler data_021b3024;
extern unsigned int func_02048c3c(void);
extern void func_020496e0(void);

void func_02049864(void) {
    ExceptionArea *area = DTCM_EXCEPTION_AREA;

    if ((u32)EXCEPTION_HANDLER >= EXCEPTION_HANDLER_MIN && (u32)EXCEPTION_HANDLER < EXCEPTION_HANDLER_LIMIT) {
        data_021b302c = EXCEPTION_HANDLER;
    } else {
        data_021b302c = 0;
    }
    if (data_021b302c == 0 || (func_02048c3c() & 0x40000000) == 0) {
        EXCEPTION_HANDLER = func_020496e0;
        area->handler = func_020496e0;
    }
    data_021b3024 = 0;
}
