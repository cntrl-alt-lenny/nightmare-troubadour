#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_021d46c0(int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02206b30(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(player, effect->id, func_ov020_0221e0b8(effect)) == 0) {
            func_ov020_021b8a00(player, 0x15);
            return 0;
        }
        func_ov020_021b8a00(player, 0x33);
        return 0x7e;
    case 0x7e:
        func_ov020_021b9ef0(player, 6, effect->id, func_ov020_0221e0b8(effect));
        return 0x7d;
    case 0x7d:
        func_ov020_021d46c0(player, Ov020_GetChosenListCard());
        return 0x7c;
    case 0x7c:
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
