#include "game/wm_records.h"

extern int func_02054ec8(WmCallback callback, int how, int threshold,
        int channel, unsigned short time);

int Wh_StartMeasuring(void (*callback)(MeasureCallback *), int channel) {
    return func_02054ec8((WmCallback)callback, 3, 17, channel, 30);
}
