/* One touch reading and the touch panel driver's work memory. */
#ifndef GAME_TOUCH_PANEL_H_
#define GAME_TOUCH_PANEL_H_

#include "game/touch_calibration.h"

typedef struct TouchSample {
    union {
        struct { unsigned short x, y; };   /* raw readings and final screen coordinates */
        struct { short pixelX, pixelY; };  /* calibration may go negative before clipping */
    };
    unsigned short touch;    /* nonzero while the stylus is down */
    unsigned short validity; /* 0: both coordinates can be used */
} TouchSample;

/* What turns one coordinate as read into a pixel. */
typedef struct {
    int origin;  /* what reads as pixel 0, in quarters of a unit */
    int dotSize; /* quarters of a unit per 64 pixels */
    int scale;   /* 0x08 / dotSize, or 0 */
} TpAxis;

typedef struct {
    TpAxis x, y;
} TpCalibration;

typedef struct {
    void (*callback)(int, int, int);
    TouchSample sample;
    unsigned short index, unk0e;
    TouchSample *samples;
    unsigned short count, unk16;
    TpCalibration calibration;  /* 0x18: gTpCalibration */
    unsigned short calibrated;  /* 0x30 */
    volatile unsigned short samplingStatus;
    volatile unsigned short errors;      /* 0x34: a bit for each kind of request that failed */
    volatile unsigned short pendingRequests;
} TpWork;

extern int TP_CalcCalibrateParam(TouchCalibration *calibration, unsigned short rawX1,
    unsigned short rawY1, unsigned short screenX1, unsigned short screenY1, unsigned short rawX2,
    unsigned short rawY2, unsigned short screenX2, unsigned short screenY2);
extern void TP_GetCalibratedPoint(TouchSample *result, const TouchSample *raw);
extern void TP_Init(void);
extern void TP_RequestSamplingAsync(void);
extern void TP_WaitBusy(int mask);
extern int TP_WaitRawResult(TouchSample *out);
extern void TPi_TpCallback(int unused, unsigned int value, int error);

#endif
