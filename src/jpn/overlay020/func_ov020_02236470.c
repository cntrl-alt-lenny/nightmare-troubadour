#include "../game/ov020_duel_link.h"

extern int func_ov020_02236724(void);
extern int func_ov020_02236638(void);
extern int func_ov020_0221d3dc(void);
extern int func_ov020_02236564(void);

int func_ov020_02236470(void) {
    if (data_ov020_0227d8b0.reply.unk300_17) {
        if (func_ov020_02236724() != 0) {
            data_ov020_0227d8b0.reply.unk300_17 = 0;
        }
        return 1;
    }
    if (data_ov020_0227d8b0.reply.unk300_15) {
        if (func_ov020_02236638() != 0) {
            data_ov020_0227d8b0.reply.unk300_15 = 0;
        }
        return 1;
    }
    if (data_ov020_0227d8b0.reply.unk300_9) {
        if (func_ov020_0221d3dc() != 0) {
            data_ov020_0227d8b0.reply.unk300_9 = 0;
        }
        return 1;
    }
    if (data_ov020_0227d8b0.reply.unk300_19) {
        if (func_ov020_02236564() != 0) {
            data_ov020_0227d8b0.reply.unk300_19 = 0;
        }
        return 1;
    }
    return 0;
}
