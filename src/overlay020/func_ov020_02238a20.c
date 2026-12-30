#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x33d];
    u8 unk33d;
    u8 unk33e;
    u8 unk33f;
} Unk_0227ff30;

extern Unk_0227ff30 data_ov020_0227ff30;
extern Ov020Effect data_ov020_02280234;
extern Ov020Effect data_ov020_0228024c;
extern int func_ov020_0222b6bc(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

int func_ov020_02238a20(void) {
    Ov020Effect *effect = &data_ov020_02280234;
    Ov020Effect *previous = &data_ov020_0228024c;
    int result;

    if (previous->id == 0) {
        previous = 0;
    }
    switch (data_ov020_0227ff30.unk33e) {
    case 0:
        gOv020_Chain.choiceState = 0;
        gOv020_Chain.handlerState = 0;
        data_ov020_0227ff30.unk33e++;
    case 1:
        gOv020_Chain.effect = effect;
        result = func_ov020_0222b6bc(effect, previous);
        if (result != 0) {
            effect->choiceOK = result > 0 ? 1 : 0;
            data_ov020_0227ff30.unk33e++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x1a, -1, effect, sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
