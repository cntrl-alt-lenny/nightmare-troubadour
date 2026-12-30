#include "game/ov020_chain_state.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_RequestChooseEffectTarget(int player, u16 id, int effectPlayer);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_021be900(int arg0, int arg1);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveEctoplasmer(Ov020Effect *effect) {
    int player;
    int slot;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        Ov020_RequestChooseEffectTarget(data_ov020_0228204c.turnPlayer, effect->id, effect->player);
        return 0x7f;
    case 0x7f:
        player = (u8)data_ov020_02282a4c.unk6c;
        slot = (u8)(data_ov020_02282a4c.unk6c >> 8);
        Ov020_TributeOwnSlot(player, slot);
        Ov020_DealEffectDamage(effect, 1 - data_ov020_0228204c.turnPlayer,
                (func_ov020_021be900(player, slot) + 1) >> 1);
        return 0;
    }
    return 0;
}
