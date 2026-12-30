#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x40];
    u16 unk40;
} Unk_02280230;

typedef struct {
    u8 pad0[0x33f];
    u8 unk33f;
} Unk_0227ff30;

extern Unk_02280230 data_ov020_02280230;
extern Unk_0227ff30 data_ov020_0227ff30;
extern Ov020Effect data_ov020_02280234;
extern Ov020Effect data_ov020_0228024c;
extern int func_ov020_0222b630(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

int func_ov020_0223894c(void) {
    int count = data_ov020_02280230.unk40;
    Ov020Effect *effect = &data_ov020_02280234;
    Ov020Effect *previous = count != 0 ? &data_ov020_0228024c : 0;

    switch (data_ov020_0227ff30.unk33f) {
    case 0:
        gOv020_Chain.resolveResult = 0x80;
        gOv020_Chain.resolveValue = 0;
        data_ov020_0227ff30.unk33f++;
    case 1:
        gOv020_Chain.effect = effect;
        gOv020_Chain.resolveResult = func_ov020_0222b630(effect, previous);
        if (gOv020_Chain.resolveResult == 0) {
            data_ov020_0227ff30.unk33f++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x18, -1, effect, (count + 1) * sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
