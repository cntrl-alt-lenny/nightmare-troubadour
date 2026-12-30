#include "../game/ov020_field.h"
#include "game/ov020_areas.h"
#include "../game/ov020_effects.h"
#include "../game/ov020_slot_effects.h"

void Ov020_RemoveLinksFromSlot(int sourcePlayer, int sourceSlot) {
    int player, slot;
    unsigned int source;
    unsigned int index, next;
    Ov020Node *node;

    player = 0;
    source = (unsigned char)sourcePlayer | ((unsigned char)sourceSlot << 8);
    do {
        for (slot = 0; slot <= PLAYER_EFFECTS; slot++) {
            index = Ov020_GetSlot(player, slot)->chain;
            while (index != 0) {
                node = &data_ov020_0227fb74[index];
                next = node->next;
                if (node->kind >= FIRST_LINK_KIND && node->source == (u16)source) {
                    Ov020_DeleteEffectNode(index);
                }
                index = next;
            }
        }
        player++;
    } while (player < 2);
}
