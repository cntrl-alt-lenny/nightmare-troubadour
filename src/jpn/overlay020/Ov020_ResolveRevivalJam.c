#include "../game/ov020_activation.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_card_search.h"

extern int Ov020_CanActivateBattleLossOrStandbyRevival(Ov020Effect *effect, Ov020Effect *context);
extern void func_ov020_0223ed30(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

int Ov020_ResolveRevivalJam(Ov020Effect *effect, Ov020Effect *previous) {
    int index;

    if (effect->event != 2) {
        return 0;
    }
    if (Ov020_CanActivateBattleLossOrStandbyRevival(effect, previous) == 0) {
        return 0;
    }
    index = Ov020_FindInGrave(effect->player, effect->copy);
    func_ov020_0223ed30(effect->player, &gOv020_Duel.players[effect->player & 1].grave[index], 1,
            1, 0x20);
    return 0;
}
