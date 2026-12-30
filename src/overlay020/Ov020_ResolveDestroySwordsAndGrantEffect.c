#include "game/ov020_effect.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveDestroySwordsAndGrantEffect(Ov020Effect *effect) {
    int i;
    int mask = 0;

    for (i = 5; i < 10; i++) {
        u16 id = Ov020_GetSlot(1 - effect->player, i)->card.id;

        if (Ov020_GetSlot(1 - effect->player, i)->faceUp != 0 && id == 0x1102) {
            mask |= 1 << (i + ((1 - effect->player) << 4));
        }
    }
    Ov020_DestroySlots(effect, mask);
    if (mask != 0) {
        int player = effect->player;
        int countdown = data_ov020_0228204c.turnPlayer != player;

        if (data_ov020_0228204c.turnPlayer == player && data_ov020_0228204c.phase == 4) {
            countdown = 2;
        }
        Ov020_QueueAddPlayerEffect(player, effect->id, (u16)(((u8)(countdown & 0xf) << 4) | 1), 0);
    }
    return 0;
}
