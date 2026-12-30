#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x6e];
    u16 unk6E;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);

int Ov020_ResolveDestroyOnTwoOfThreeHeads(Ov020Effect *effect) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location)) {
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            Ov020_RequestCoinToss(effect->player, effect->slot, 3, 1);
            return 0x7f;
        case 0x7f:
            if (data_ov020_02282a4c.unk6E >= 2) {
                Ov020_TryDestroyFirstTarget(effect);
            }
            return 0;
        }
    }
    return 0;
}
