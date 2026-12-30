#include "game/sprite_cell.h"
#include <nnsys/fnd_heap.h>
#include "game/main_shared.h"
#include "game/ov015_shared.h"

extern void func_02007320(void *p);
extern char *func_ov000_021c2c00(char *text);
extern void func_ov015_02265784(const char *text);
extern int func_02000b40(TextState *arg0);
extern Sprite *func_020060f0(int arg0, int arg1);

static inline void Free(void *p) {
    func_02007320(p);
    NNS_FndFreeToExpHeap((char *)data_02096f64.unk2c, p);
}

void func_ov015_02265534(void) {
    Ov015Work *state = &data_ov015_0226a4a8;
    Ov015_0226b9c4 *work = &data_ov015_0226b9c4;
    int timer = work->unk64;
    int i;
    int y;
    int x;

    if (timer == 0) {
        u32 id = state->unk1494_26;

        if (work->unk60_11 != id && id <= 7) {
            work->unk60_11 = id;
            if (work->unk70 != 0) {
                Free(work->unk70);
            }
            work->unk70 = func_ov000_021c2c00(GameText_Get(state->unk1494_0 * 9 + (state->unk1494_26 + 0x2f0)));
            func_ov015_02265784(work->unk70);
            if (work->unk70 != 0) {
                Free(work->unk70);
                work->unk70 = 0;
            }
        }
        work->unk60_19 = 0xff;
    }
    timer++;
    if (timer > 0x1ff) {
        timer = 0;
    }
    work->unk64 = timer;
    y = 0xcc - work->unk68_9 * 8;
    x = 0x102 - (work->unk64 & 0x1ff);
    func_02000b40(&work->unk24);
    for (i = 0; i < 16; i++) {
        Sprite *oam = func_020060f0(2, 0x11);

        oam->attr01 = 0;
        oam->attr2 = 0;
        oam->shape = 1;
        oam->size = 1;
        oam->tile = (0x80 + i * 4) >> 2;
        oam->palette = 1;
        oam->priority = 0;
        oam->x = x + i * 32 % 256;
        oam->y = y + i / 8 * 8;
    }
}
