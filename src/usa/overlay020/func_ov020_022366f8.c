#include "../game/ov020_duel_link.h"

extern int func_ov020_022369ac(void);
extern int func_ov020_022368c0(void);
extern int func_ov020_0221d664(void);
extern int func_ov020_022367ec(void);

int func_ov020_022366f8(void) {
    if (data_ov020_0227db50.reply.unk300_17) {
        if (func_ov020_022369ac() != 0) {
            data_ov020_0227db50.reply.unk300_17 = 0;
        }
        return 1;
    }
    if (data_ov020_0227db50.reply.unk300_15) {
        if (func_ov020_022368c0() != 0) {
            data_ov020_0227db50.reply.unk300_15 = 0;
        }
        return 1;
    }
    if (data_ov020_0227db50.reply.unk300_9) {
        if (func_ov020_0221d664() != 0) {
            data_ov020_0227db50.reply.unk300_9 = 0;
        }
        return 1;
    }
    if (data_ov020_0227db50.reply.unk300_19) {
        if (func_ov020_022367ec() != 0) {
            data_ov020_0227db50.reply.unk300_19 = 0;
        }
        return 1;
    }
    return 0;
}
