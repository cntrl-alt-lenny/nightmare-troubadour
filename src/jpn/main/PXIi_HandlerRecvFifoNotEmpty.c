#include <nitro/io.h>
#include "../game/pxi_callbacks.h"
#include <nitro/os_irq.h>

void PXIi_HandlerRecvFifoNotEmpty(void) {
    PxiWord word;
    int status;

    for (;;) {
        if (REG_IPCFIFOCNT & 0x4000) {
            REG_IPCFIFOCNT |= 0xc000;
            status = -3;
        } else {
            int irq = OS_DisableIrq();

            if (REG_IPCFIFOCNT & 0x100) {
                OS_RestoreIrq(irq);
                status = -4;
            } else {
                word.raw = REG_IPCFIFORECV;
                OS_RestoreIrq(irq);
                status = 0;
            }
        }
        if (status == -4) {
            return;
        }
        if (status == -3) {
            continue;
        }
        if (word.bits.tag != 0) {
            void (*handler)(int, void *, int) = gPxiFifoCallbacks[word.bits.tag];
            if (handler != 0) {
                handler(word.bits.tag, (void *)word.bits.data, word.bits.error);
            } else if (word.bits.error == 0) {
                word.raw |= 0x20;
                if (REG_IPCFIFOCNT & 0x4000) {
                    REG_IPCFIFOCNT |= 0xc000;
                } else {
                    int irq = OS_DisableIrq();

                    if (REG_IPCFIFOCNT & 2) {
                        OS_RestoreIrq(irq);
                    } else {
                        REG_IPCFIFOSEND = word.raw;
                        OS_RestoreIrq(irq);
                    }
                }
            }
        }
    }
}
