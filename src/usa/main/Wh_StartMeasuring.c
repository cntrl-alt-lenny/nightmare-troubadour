#include "game/wm_records.h"

extern int func_0205423c(WmCallback callback, int how, int threshold,
        int channel, unsigned short time);

int Wh_StartMeasuring(WmCallback callback, int channel) {
    return func_0205423c(callback, 3, 17, channel, 30);
}
