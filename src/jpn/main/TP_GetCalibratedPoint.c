#include "../game/touch_driver.h"

/* A reading in pixels, kept on the screen. Without a calibration the reading stays as it is. */
void TP_GetCalibratedPoint(TouchSample *result, const TouchSample *raw) {
    if (gTpWork.calibrated == 0) {
        *result = *raw;
        return;
    }
    {
        TpCalibration *calibration = &gTpCalibration;

        result->touch = raw->touch;
        result->validity = raw->validity;
        if (raw->touch == 0) {
            result->pixelX = 0;
            result->pixelY = 0;
            return;
        }
        result->pixelX = (((long long)(raw->x * 4) - calibration->x.origin) *
                     calibration->x.scale) >> 22;
        if (result->pixelX < 0) {
            result->pixelX = 0;
        } else if (result->pixelX > 255) {
            result->pixelX = 255;
        }
        result->pixelY = (((long long)(raw->y * 4) - calibration->y.origin) *
                     calibration->y.scale) >> 22;
        if (result->pixelY < 0) {
            result->pixelY = 0;
        } else if (result->pixelY > 191) {
            result->pixelY = 191;
        }
    }
}
