#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_link.h"

extern Ov020Effect data_ov020_0227dbcc;
extern int func_ov020_02229248(Ov020Effect *effect, Ov020Effect *previous);

int func_ov020_02236564(void) {
    int count = data_ov020_0227dbb0.unk40;
    Ov020Effect *effect = data_ov020_0227dbb4;
    Ov020Effect *previous = count != 0 ? &data_ov020_0227dbcc : 0;

    switch (data_ov020_0227d8b0.reply.unk33f) {
    case 0:
        gOv020_Chain.resolveResult = 0x80;
        gOv020_Chain.resolveValue = 0;
        data_ov020_0227d8b0.reply.unk33f++;
    case 1:
        gOv020_Chain.effect = effect;
        gOv020_Chain.resolveResult = func_ov020_02229248(effect, previous);
        if (gOv020_Chain.resolveResult == 0) {
            data_ov020_0227d8b0.reply.unk33f++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x18, -1, effect, (count + 1) * sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
