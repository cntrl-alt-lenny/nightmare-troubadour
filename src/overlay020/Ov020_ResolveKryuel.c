#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    char pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov020_ResolveDestroyTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveKryuel(Ov020Effect *effect, Ov020Effect *previous) {
    int target;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            target = Ov020_GetTargetSlot(effect, 0);
            if (Ov020_EffectStillFitsSlot(effect, (u8)target, (u8)((u16)target >> 8))) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    data_ov020_0228204c.dialogResult = Ov020_Random(2);
                } else {
                    Ov020_AskForCoinChoice(0x38);
                }
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov020_RequestCoinToss(effect->player, effect->slot, 1, data_ov020_0228204c.dialogResult == 0);
        return 0x7e;
    case 0x7e:
        if (data_ov020_02282a4c.unk6e == 0) {
            return 0;
        }
        return Ov020_ResolveDestroyTarget(effect, previous);
    }
    return 0;
}
