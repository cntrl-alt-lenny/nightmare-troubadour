#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern int Ov020_FindFreeMonsterZone(int player);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *context) {
    int player = effect->player ^ effect->swapPlayer;
    int summonFlags;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(player, effect->id, func_ov020_0221e0b8(effect)) == 0) {
            func_ov020_021b8a00(effect->player, 0x122);
            return 0x7d;
        }
        func_ov020_021b8a00(effect->player, 0x11d);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(player, 6, effect->id, func_ov020_0221e0b8(effect));
        return 0x7e;
    case 0x7e:
        data_ov020_02280274.targetIndex = Ov020_FindFreeMonsterZone(player);
        summonFlags = 0;
        switch (effect->id) {
        case 0x10e4:
            if (Ov020_GetChosenListCard()->id == 0xfe5) {
                summonFlags = 1;
            }
            break;
        case 0x1642:
        case 0x167d:
        case 0x1817:
            summonFlags = 1;
            break;
        }
        func_ov020_022410f8(player, Ov020_GetChosenListCard(), 1, (u16)summonFlags | (effect->id << 16));
        return 0x78;
    case 0x7d:
        Ov020_QueueSetHandOpen(effect->player, 1);
        return 0x7c;
    case 0x7c:
        func_ov020_02238da8(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueSetHandOpen(effect->player, 0);
        return 0x78;
    case 0x78:
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
