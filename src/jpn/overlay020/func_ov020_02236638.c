#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_link.h"

extern Ov020Effect data_ov020_0227dbcc;
extern int func_ov020_022292d4(Ov020Effect *effect, Ov020Effect *previous);

int func_ov020_02236638(void) {
    Ov020Effect *effect = data_ov020_0227dbb4;
    Ov020Effect *previous = &data_ov020_0227dbcc;
    int result;

    if (previous->id == 0) {
        previous = 0;
    }
    switch (data_ov020_0227d8b0.reply.unk33e) {
    case 0:
        gOv020_Chain.choiceState = 0;
        gOv020_Chain.handlerState = 0;
        data_ov020_0227d8b0.reply.unk33e++;
    case 1:
        gOv020_Chain.effect = effect;
        result = func_ov020_022292d4(effect, previous);
        if (result != 0) {
            effect->choiceOK = result > 0 ? 1 : 0;
            data_ov020_0227d8b0.reply.unk33e++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x1a, -1, effect, sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
