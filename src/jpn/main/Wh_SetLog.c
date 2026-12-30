#include <nitro/os_irq.h>

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;

void Wh_SetLog(TraceFunc callback) {
    int irq = OS_DisableIrq();
    gWhLog = callback;
    OS_RestoreIrq(irq);
}
