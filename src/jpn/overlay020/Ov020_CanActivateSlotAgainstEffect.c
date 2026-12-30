#include "../game/ov020_player.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_selection.h"

int Ov020_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov020Effect *other) {
    Ov020Effect card;
    int *z = (int *)&card;
    int id;
    z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
    id = Ov020_GetSlot(side, zone)->card.id;
    if (id == 0) return 0;
    card.player = (u16)side;
    card.slot = (u16)zone;
    card.id = id;
    card.swapPlayer = (u16)(player != side);
    card.copy = (u16)(Ov020_GetSlot(side, zone)->card.player +
                       (Ov020_GetSlot(side, zone)->card.index << 1));
    if (Ov020_GetSlot(side, zone)->faceUp != 0)
        return Ov020_CanUseFaceUpEffect(&card, other);
    return Ov020_CanPlayHandOrSetCard(&card, other);
}
