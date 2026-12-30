#include "game/ov015_entry.h"

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
} Ov015State;

typedef struct {
    u8 pad0[0x1000];
    Ov015State unk1000;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern u32 func_ov015_0226480c(Ov015Entry *self);
extern int func_ov015_02264634(int x, int y);

int func_ov015_02264538(int *x, int *y) {
    Ov015Work *work = &data_ov015_0226a4a8;
    Ov015Entry *entries = data_ov015_0226b424;
    int i = 0;

    if (i < data_ov015_0226b4a8.unk490) {
        do {
            if (entries[i].unk1C_12) {
                int busy = 1;

                if (entries[i].unk1C_13 <= 30 && (!entries[i].unk1C_21 || entries[i].unk1C_13 == 0)) {
                    busy = 0;
                }
                if ((busy || func_ov015_0226480c(&entries[i])) && func_ov015_02264634(entries[i].unk4, entries[i].unk8)) {
                    *x = entries[i].unk4;
                    *y = entries[i].unk8;
                    return 1;
                }
            }
            i++;
        } while (i < work->unk1000.unk490);
    }
    return 0;
}
