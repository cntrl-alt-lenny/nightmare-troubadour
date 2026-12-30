#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"

/* No parameter list: the filter passed here is defined without parameters, others take some. */
typedef int (*TargetFilter)();
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void Ov020_QueueWait(int threshold);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_02201264(void);

int Ov020_ResolveRevealHiddenCards(Ov020Effect *effect) {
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
                    func_ov020_021d5e88(player, j, 1);
                }
            }
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            Ov020_QueueWait(30);
        } else {
            func_ov020_0222c5a4(func_ov020_02201264);
        }
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            int player = i ^ effect->player;

            for (j = 0; j <= 10; j++) {
                if (Ov020_EffectStillFitsSlot(effect, player, j)) {
                    func_ov020_021d5e88(player, j, 0);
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
