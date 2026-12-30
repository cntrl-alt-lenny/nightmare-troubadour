#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveDestroySwordsAndGrantEffect(Ov020Effect *effect) {
    int i;
    int mask = 0;

    for (i = 5; i < 10; i++) {
        u16 id = func_ov020_021ca8b8(1 - effect->player, i)->id;

        if (func_ov020_021ca8b8(1 - effect->player, i)->unkC != 0 && id == 0x1102) {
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
