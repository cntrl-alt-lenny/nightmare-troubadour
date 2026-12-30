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

extern void func_ov020_021b89ac(void);
extern void func_ov020_021d88c4(void);
extern int func_ov020_021ec388(void);
extern int func_ov020_02229288(void);
extern int func_ov020_02228a00(void);
extern void func_ov020_02228f0c(int standbyPlayer, int skip);
extern int Ov020_ApplyCrushCard(void);
extern int Ov020_ApplyDeckDevastationVirus(void);
extern int Ov020_RecheckConvulsionOfNature(void);
extern int func_ov020_022279a8(void);
extern int func_ov020_022286bc(void);
extern int func_ov020_0222805c(void);
extern int func_ov020_022270c4(void);
extern int func_ov020_022277e0(void);
extern int func_ov020_02227ba8(void);
extern int func_ov020_022288d8(void);
extern int func_ov020_02226b80(void);
extern int func_ov020_02227510(void);
extern int func_ov020_02226fd0(void);
extern int func_ov020_022269c8(void);
extern int Ov020_RecheckExodiaNecross(void);
extern int func_ov020_02226750(void);
extern int func_ov020_02228494(void);
extern int Ov020_RecheckThunderNyanNyan(void);
extern int Ov020_RecheckMysticalBeastSerket(void);
extern int func_ov020_021c3cac(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_QueueHandShuffle(int player);
extern void func_ov020_021d4248(int player, int slot);
extern int func_ov020_021d48c0(int player, int slot);
extern int func_ov020_021d4b84(int player, int slot);
extern void Ov020_EndEventGroup(void);

int func_ov020_02226480(void) {
    int player;
    int slot;
    int pass;

    if (data_ov020_0227fc6c.recheckField == 0) {
        return 0;
    }
    func_ov020_021b89ac();
    if (data_ov020_0227fc6c.linked != 0 && data_ov020_0227fc6c.turnPlayer != gOv020_DuelInfo.localPlayer) {
        return 0;
    }
    func_ov020_021d88c4();
    if (func_ov020_021ec388() || func_ov020_02229288() || func_ov020_02228a00()) {
        goto changed;
    }
    func_ov020_02228f0c(-1, 0);
    if (Ov020_ApplyCrushCard() || Ov020_ApplyDeckDevastationVirus() || Ov020_RecheckConvulsionOfNature() ||
        func_ov020_022279a8() || func_ov020_022286bc() || func_ov020_0222805c() ||
        func_ov020_022270c4() || func_ov020_022277e0() || func_ov020_02227ba8() ||
        func_ov020_022288d8() || func_ov020_02226b80() || func_ov020_02227510() ||
        func_ov020_02226fd0() || func_ov020_022269c8() || Ov020_RecheckExodiaNecross()) {
        goto changed;
    }
    if (!(gOv020_Duel.flags & 1)) {
        if (func_ov020_02226750() || func_ov020_02228494() || Ov020_RecheckThunderNyanNyan() ||
            Ov020_RecheckMysticalBeastSerket()) {
            goto changed;
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227fc6c.turnPlayer ^ pass;
        if (func_ov020_021c3cac(player)) {
            Ov020_QueueSetHandOpen(player, 1);
        } else {
            Ov020_QueueSetHandOpen(player, 0);
            if ((((Unk_021ca8b8 *)Ov020_GetSlot(player, 11))->unk14 >> 2) & 1) {
                Ov020_QueueHandShuffle(player);
            }
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227fc6c.turnPlayer ^ pass;
        for (slot = 0; slot < 5; slot++) {
            if (((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->id) {
                if (((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unkc == 0) {
                    func_ov020_021d4248(player, slot);
                }
                if (func_ov020_021d48c0(player, slot) || func_ov020_021d4b84(player, slot)) {
                    goto changed;
                }
            }
        }
    }
    Ov020_EndEventGroup();
    data_ov020_0227fc6c.recheckField = 0;
    data_ov020_0227fc6c.unka00 = 0;
    return 0;
changed: /* End the event group once when a change interrupts either scan. */
    Ov020_EndEventGroup();
    return 1;
}
