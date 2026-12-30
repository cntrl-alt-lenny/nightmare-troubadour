#include "../game/ov020_player_fields.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"

extern unsigned int Card_GetType(int id);

int Ov020_CanActivateGraverobber(Ov020Effect *self, Ov020Effect *unusedContext) {
    unsigned int i = 0;
    if (i < gOv020_Duel_GraveCount[(1 - self->player) & 1].value) {
        do {
            Ov020CardWord *e = gOv020_Duel.players[(1 - self->player) & 1].grave;
            if (Card_GetType((unsigned short)e[i].id) == 0x16) {
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[(1 - self->player) & 1].graveCount);
    }
    return 0;
}
