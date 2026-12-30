#include "../game/ov020_events.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player.h"

int func_ov020_021d8568(Ov020Node *node, void *context) {
    SlotDepartureEvent *event = context;

    if (node->kind == 10) {
        int player = node->pair & 0xff;
        int slot = (node->pair >> 8) & 0xff;

        if (player != event->controller) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x18d1) {
                func_ov020_021de420((((unsigned int)player << 31) & 0x80000000) | 0x2c4e18d1,
                                    (u16)(Ov020_GetSlot(player, slot)->card.index * 2 +
                                          Ov020_GetSlot(player, slot)->card.player),
                                    event->raw);
            }
        }
    }
    return 0;
}
