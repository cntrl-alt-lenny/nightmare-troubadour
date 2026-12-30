#include "game/ov020_duel_link.h"

extern int func_ov020_02238b0c(void);
extern int func_ov020_02238a20(void);
extern int func_ov020_0221f798(void);
extern int func_ov020_0223894c(void);

int func_ov020_02238858(void) {
    if (data_ov020_0227ff30.reply.unk300_17) {
        if (func_ov020_02238b0c() != 0) {
            data_ov020_0227ff30.reply.unk300_17 = 0;
        }
        return 1;
    }
    if (data_ov020_0227ff30.reply.unk300_15) {
        if (func_ov020_02238a20() != 0) {
            data_ov020_0227ff30.reply.unk300_15 = 0;
        }
        return 1;
    }
    if (data_ov020_0227ff30.reply.unk300_9) {
        if (func_ov020_0221f798() != 0) {
            data_ov020_0227ff30.reply.unk300_9 = 0;
        }
        return 1;
    }
    if (data_ov020_0227ff30.reply.unk300_19) {
        if (func_ov020_0223894c() != 0) {
            data_ov020_0227ff30.reply.unk300_19 = 0;
        }
        return 1;
    }
    return 0;
}
