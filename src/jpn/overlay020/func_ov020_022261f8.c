#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u8 pad4[8];
    int unkc;
    u8 pad10[4];
    u32 unk14;
} Unk_021ca8b8;

extern void func_ov020_021b8868(void);
extern void func_ov020_021d86fc(void);
extern int func_ov020_021ec190(void);
extern int func_ov020_02229000(void);
extern int func_ov020_02228778(void);
extern void func_ov020_02228c84(int standbyPlayer, int skip);
extern int Ov020_ApplyCrushCard(void);
extern int Ov020_ApplyDeckDevastationVirus(void);
extern int Ov020_RecheckConvulsionOfNature(void);
extern int func_ov020_02227720(void);
extern int func_ov020_02228434(void);
extern int func_ov020_02227dd4(void);
extern int func_ov020_02226e3c(void);
extern int func_ov020_02227558(void);
extern int func_ov020_02227920(void);
extern int func_ov020_02228650(void);
extern int func_ov020_022268f8(void);
extern int func_ov020_02227288(void);
extern int func_ov020_02226d48(void);
extern int func_ov020_02226740(void);
extern int Ov020_RecheckExodiaNecross(void);
extern int func_ov020_022264c8(void);
extern int func_ov020_0222820c(void);
extern int Ov020_RecheckThunderNyanNyan(void);
extern int Ov020_RecheckMysticalBeastSerket(void);
extern int func_ov020_021c3b68(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_QueueHandShuffle(int player);
extern void func_ov020_021d4080(int player, int slot);
extern int func_ov020_021d46f8(int player, int slot);
extern int func_ov020_021d49bc(int player, int slot);
extern void Ov020_EndEventGroup(void);

int func_ov020_022261f8(void) {
    int player;
    int slot;
    int pass;

    if (data_ov020_0227f9cc.recheckField == 0) {
        return 0;
    }
    func_ov020_021b8868();
    if (data_ov020_0227f9cc.linked != 0 && data_ov020_0227f9cc.turnPlayer != gOv020_DuelInfo.localPlayer) {
        return 0;
    }
    func_ov020_021d86fc();
    if (func_ov020_021ec190() || func_ov020_02229000() || func_ov020_02228778()) {
        goto changed;
    }
    func_ov020_02228c84(-1, 0);
    if (Ov020_ApplyCrushCard() || Ov020_ApplyDeckDevastationVirus() || Ov020_RecheckConvulsionOfNature() ||
        func_ov020_02227720() || func_ov020_02228434() || func_ov020_02227dd4() ||
        func_ov020_02226e3c() || func_ov020_02227558() || func_ov020_02227920() ||
        func_ov020_02228650() || func_ov020_022268f8() || func_ov020_02227288() ||
        func_ov020_02226d48() || func_ov020_02226740() || Ov020_RecheckExodiaNecross()) {
        goto changed;
    }
    if (!(gOv020_Duel.flags & 1)) {
        if (func_ov020_022264c8() || func_ov020_0222820c() || Ov020_RecheckThunderNyanNyan() ||
            Ov020_RecheckMysticalBeastSerket()) {
            goto changed;
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227f9cc.turnPlayer ^ pass;
        if (func_ov020_021c3b68(player)) {
            Ov020_QueueSetHandOpen(player, 1);
        } else {
            Ov020_QueueSetHandOpen(player, 0);
            if ((((Unk_021ca8b8 *)Ov020_GetSlot(player, 11))->unk14 >> 2) & 1) {
                Ov020_QueueHandShuffle(player);
            }
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227f9cc.turnPlayer ^ pass;
        for (slot = 0; slot < 5; slot++) {
            if (((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->id) {
                if (((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unkc == 0) {
                    func_ov020_021d4080(player, slot);
                }
                if (func_ov020_021d46f8(player, slot) || func_ov020_021d49bc(player, slot)) {
                    goto changed;
                }
            }
        }
    }
    Ov020_EndEventGroup();
    data_ov020_0227f9cc.recheckField = 0;
    data_ov020_0227f9cc.unka00 = 0;
    return 0;
changed: /* End the event group once when a change interrupts either scan. */
    Ov020_EndEventGroup();
    return 1;
}
