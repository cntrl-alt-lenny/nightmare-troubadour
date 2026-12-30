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

extern void *func_02026e38(int card);
extern int func_ov000_021b86cc(GraphicsFile *src, u16 *dst);
extern void func_02007214(void *p);
extern void func_02028a70(int card);
extern void func_020289fc(void);
extern BOOL func_02027d00(void);

void func_ov011_0227b104(void) {
    Ov011_0227b6b0 *self = &data_ov011_02290310;
    int card;
    void *map;

    if (((CardTextStateView *)CardText_GetState())->unk0 == 0) {
        return;
    }
    card = self->unk0;
    if (card != ((CardTextStateView *)CardText_GetState())->unk4 && card != 0) {
        map = func_02026e38(card);
        func_ov000_021b86cc(map, G2S_GetBG3ScrPtr());
        func_02007214(map);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, map);
    }
    func_02028a70(self->unk0);
    if (CardText_Update() && (data_02093340.unk44 & 0x300)) {
        func_020289fc();
    }
    if (func_02027d00()) {
        Ov000_ShowPlanes(1, 8);
    } else {
        Ov000_HidePlanes(1, 8);
    }
}
