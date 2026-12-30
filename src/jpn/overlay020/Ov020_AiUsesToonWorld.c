#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_ai.h"

extern int Card_IsToon(int id);

int Ov020_AiUsesToonWorld(Ov020Effect *effect, Ov020Effect *previous) {
    unsigned int i;

    if (Ov020_AiAcceptsFieldDuplicate(effect, previous) == 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            Ov020CardWord *entry = &DUEL.players[effect->player & 1].hand[i];
            if (Card_IsToon(entry->id) != 0) {
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
