#include "../game/ov020_field_selection.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"

typedef int (*TargetFilter)(int player, int area, int index);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021d3dcc(int player, int slot, int faceUp);
extern void Ov020_QueueWait(int threshold);
extern int func_ov020_021ff15c(int unusedPlayer, int unusedArea, int unusedIndex);

int Ov020_ResolveRevealHiddenCards(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int j, i;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->id == 0x184d) {
            Ov020_QueueSetHandOpen(1 - effect->player, 1);
        }
        for (i = 0; i < 2; i++) {
            int player = i ^ effect->player;

            for (j = 0; j <= 10; j++) {
                if (Ov020_EffectStillFitsSlot(effect, player, j)) {
                    func_ov020_021d3dcc(player, j, 1);
                }
            }
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            Ov020_QueueWait(30);
        } else {
            func_ov020_0222a444(func_ov020_021ff15c);
        }
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            int player = i ^ effect->player;

            for (j = 0; j <= 10; j++) {
                if (Ov020_EffectStillFitsSlot(effect, player, j)) {
                    func_ov020_021d3dcc(player, j, 0);
                }
            }
        }
        if (effect->id == 0x184d) {
            Ov020_QueueSetHandOpen(1 - effect->player, 0);
        }
        return 0;
    }
    return 0;
}
