typedef struct {
    short x, y, dx, dy;
} TouchCalibration;

extern void TP_Init(void);
extern int TP_GetUserInfo(TouchCalibration *out);
extern void TP_SetCalibrateParam(TouchCalibration *p);
extern void OS_HaltForever(void);

void func_020067fc(void) {
    TouchCalibration calibration;

    TP_Init();
    if (TP_GetUserInfo(&calibration) != 0) {
        TP_SetCalibrateParam(&calibration);
    } else {
        OS_HaltForever();
    }
}
