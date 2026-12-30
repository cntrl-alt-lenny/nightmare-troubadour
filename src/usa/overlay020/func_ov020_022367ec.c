#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_link.h"

extern Ov020Effect data_ov020_0227de6c;
extern int func_ov020_022294d0(Ov020Effect *effect, Ov020Effect *previous);

int func_ov020_022367ec(void) {
    int count = data_ov020_0227de50.unk40;
    Ov020Effect *effect = data_ov020_0227de54;
    Ov020Effect *previous = count != 0 ? &data_ov020_0227de6c : 0;

    switch (data_ov020_0227db50.reply.unk33f) {
    case 0:
        gOv020_Chain.resolveResult = 0x80;
        gOv020_Chain.resolveValue = 0;
        data_ov020_0227db50.reply.unk33f++;
    case 1:
        gOv020_Chain.effect = effect;
        gOv020_Chain.resolveResult = func_ov020_022294d0(effect, previous);
        if (gOv020_Chain.resolveResult == 0) {
            data_ov020_0227db50.reply.unk33f++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x18, -1, effect, (count + 1) * sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
