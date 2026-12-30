#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int kind, int card, int filter);
extern void Ov020_SetChosenListIndex(int index);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_021d46c0(int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSearchDeckWithAutoSelection(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
            return 0x7f;
        }
        func_ov020_021b8a00(effect->player, 0x15);
        return 0;
    case 0x7f:
        if (effect->id == 0x139d) {
            func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        } else {
            Ov020_SetChosenListIndex(0);
        }
        return 0x7e;
    case 0x7e:
        func_ov020_021d46c0(effect->player, Ov020_GetChosenListCard());
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
