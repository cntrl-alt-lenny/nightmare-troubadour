#include "game/ov020_effect.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_duel_link.h"

extern Ov020Effect data_ov020_0228024c;
extern int func_ov020_0222b748(Ov020Effect *effect, Ov020Effect *previous);

int func_ov020_02238b0c(void) {
    Ov020Effect *effect = data_ov020_02280234;
    Ov020Effect *previous = &data_ov020_0228024c;
    int result;

    if (previous->id == 0) {
        previous = 0;
    }
    switch (data_ov020_0227ff30.reply.unk33d) {
    case 0:
        gOv020_Chain.startState = 0;
        gOv020_Chain.handlerState = 0;
        data_ov020_0227ff30.reply.unk33d++;
    case 1:
        gOv020_Chain.effect = effect;
        result = func_ov020_0222b748(effect, previous);
        if (result != 0) {
            effect->startOK = result > 0 ? 1 : 0;
            data_ov020_0227ff30.reply.unk33d++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x1c, -1, effect, sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
