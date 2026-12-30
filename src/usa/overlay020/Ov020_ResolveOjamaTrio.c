#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"

extern int data_ov020_022743d4[];
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveOjamaTrio(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (func_ov020_02229638(effect, previous) == 0) {
            return 0;
        }
        Ov020_BeginEventGroup();
        gOv020_Chain.resolveValue = 0;
        return 0x7f;
    case 0x7f:
        if (gOv020_Chain.resolveValue >= 3u) {
            return 0x7e;
        } else {
            Ov020CardWord card = {0};

            card.id = data_ov020_022743d4[gOv020_Chain.resolveValue];
            func_ov020_0223efb8(1 - effect->player, &card, 1, 1, 1);
            gOv020_Chain.resolveValue++;
            return 0x7f;
        }
    case 0x7e:
        Ov020_EndEventGroup();
        break;
    }
    return 0;
}
