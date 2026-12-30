#include <nitro/io.h>
#include "../game/touch_driver.h"
#include <nitro/os_irq.h>

void TP_SetCalibrateParam(TouchCalibration *p) {
    int irq;
    int dx, dy;

    if (p == 0) {
        gTpWork.calibrated = 0;
        return;
    }
    irq = OS_DisableIrq();
    dx = p->dx;
    if (dx != 0) {
        REG_DIVCNT = 0;
        REG_DIV_NUMER_L = 0x10000000;
        REG_DIV_DENOM = (unsigned int)dx;
        gTpWork.calibration.x.origin = p->x;
        gTpWork.calibration.x.dotSize = p->dx;
        while (REG_DIVCNT & 0x8000) {
        }
        gTpWork.calibration.x.scale = REG_DIV_RESULT_L;
    } else {
        gTpWork.calibration.x.origin = 0;
        gTpWork.calibration.x.dotSize = 0;
        gTpWork.calibration.x.scale = 0;
    }
    dy = p->dy;
    if (dy != 0) {
        REG_DIVCNT = 0;
        REG_DIV_NUMER_L = 0x10000000;
        REG_DIV_DENOM = (unsigned int)dy;
        gTpWork.calibration.y.origin = p->y;
        gTpWork.calibration.y.dotSize = p->dy;
        while (REG_DIVCNT & 0x8000) {
        }
        gTpWork.calibration.y.scale = REG_DIV_RESULT_L;
    } else {
        gTpWork.calibration.y.origin = 0;
        gTpWork.calibration.y.dotSize = 0;
        gTpWork.calibration.y.scale = 0;
    }
    OS_RestoreIrq(irq);
    gTpWork.calibrated = 1;
}
