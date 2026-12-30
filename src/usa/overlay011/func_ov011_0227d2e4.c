#include "../game/graphics_file.h"
#include <nitro/g2.h>
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/card_text.h"
#include "../game/ov011_shared.h"

typedef struct {
    int unk0;
    int unk4;
} CardTextStateView;

extern void *func_02026e80(int card);
extern int func_ov000_021b87cc(GraphicsFile *src, u16 *dst);
extern void func_02007244(void *p);
extern void func_02028ab0(int card);
extern void func_02028a3c(void);
extern BOOL func_02027d48(void);

void func_ov011_0227d2e4(void) {
    Ov011_0227b6b0 *self = &data_ov011_022924f0;
    int card;
    void *map;

    if (((CardTextStateView *)CardText_GetState())->unk0 == 0) {
        return;
    }
    card = self->unk0;
    if (card != ((CardTextStateView *)CardText_GetState())->unk4 && card != 0) {
        map = func_02026e80(card);
        func_ov000_021b87cc(map, G2S_GetBG3ScrPtr());
        func_02007244(map);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, map);
    }
    func_02028ab0(self->unk0);
    if (CardText_Update() && (data_020933a0.unk44 & 0x300)) {
        func_02028a3c();
    }
    if (func_02027d48()) {
        Ov000_ShowPlanes(1, 8);
    } else {
        Ov000_HidePlanes(1, 8);
    }
}
