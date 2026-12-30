#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u8 pad4[8];
    int unkc;
    u8 pad10[4];
    u32 unk14;
} Unk_021ca8b8;

extern void func_ov020_021baa4c(void);
extern void func_ov020_021da980(void);
extern int func_ov020_021ee454(void);
extern int func_ov020_0222b3e8(void);
extern int func_ov020_0222ab60(void);
extern void func_ov020_0222b06c(int standbyPlayer, int skip);
extern int Ov020_ApplyCrushCardVirus(void);
extern int Ov020_ApplyDeckDevastationVirus(void);
extern int Ov020_RecheckConvulsionOfNature(void);
extern int func_ov020_02229b08(void);
extern int func_ov020_0222a81c(void);
extern int func_ov020_0222a1bc(void);
extern int func_ov020_02229224(void);
extern int func_ov020_02229940(void);
extern int func_ov020_02229d08(void);
extern int func_ov020_0222aa38(void);
extern int func_ov020_02228ce0(void);
extern int func_ov020_02229670(void);
extern int func_ov020_02229130(void);
extern int func_ov020_02228b28(void);
extern int Ov020_RecheckExodiaNecross(void);
extern int func_ov020_022288b0(void);
extern int func_ov020_0222a5f4(void);
extern int Ov020_RecheckThunderNyanNyan(void);
extern int Ov020_RecheckMysticalBeastSerket(void);
extern int func_ov020_021c5d68(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_QueueHandShuffle(int player);
extern void func_ov020_021d6304(int player, int slot);
extern int func_ov020_021d697c(int player, int slot);
extern int func_ov020_021d6c40(int player, int slot);
extern void Ov020_EndEventGroup(void);

int func_ov020_022285e0(void) {
    int player;
    int slot;
    int pass;

    if (data_ov020_0228204c.recheckField == 0) {
        return 0;
    }
    func_ov020_021baa4c();
    if (data_ov020_0228204c.linked != 0 && data_ov020_0228204c.turnPlayer != gOv020_DuelInfo.localPlayer) {
        return 0;
    }
    func_ov020_021da980();
    if (func_ov020_021ee454() || func_ov020_0222b3e8() || func_ov020_0222ab60()) {
        goto changed;
    }
    func_ov020_0222b06c(-1, 0);
    if (Ov020_ApplyCrushCardVirus() || Ov020_ApplyDeckDevastationVirus() || Ov020_RecheckConvulsionOfNature() ||
        func_ov020_02229b08() || func_ov020_0222a81c() || func_ov020_0222a1bc() ||
        func_ov020_02229224() || func_ov020_02229940() || func_ov020_02229d08() ||
        func_ov020_0222aa38() || func_ov020_02228ce0() || func_ov020_02229670() ||
        func_ov020_02229130() || func_ov020_02228b28() || Ov020_RecheckExodiaNecross()) {
        goto changed;
    }
    if (!(gOv020_Duel.flags & 1)) {
        if (func_ov020_022288b0() || func_ov020_0222a5f4() || Ov020_RecheckThunderNyanNyan() ||
            Ov020_RecheckMysticalBeastSerket()) {
            goto changed;
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        if (func_ov020_021c5d68(player)) {
            Ov020_QueueSetHandOpen(player, 1);
        } else {
            Ov020_QueueSetHandOpen(player, 0);
            if ((((Unk_021ca8b8 *)Ov020_GetSlot(player, 11))->unk14 >> 2) & 1) {
                Ov020_QueueHandShuffle(player);
            }
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        for (slot = 0; slot < 5; slot++) {
            if (((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->id) {
                if (((Unk_021ca8b8 *)Ov020_GetSlot(player, slot))->unkc == 0) {
                    func_ov020_021d6304(player, slot);
                }
                if (func_ov020_021d697c(player, slot) || func_ov020_021d6c40(player, slot)) {
                    goto changed;
                }
            }
        }
    }
    Ov020_EndEventGroup();
    data_ov020_0228204c.recheckField = 0;
    data_ov020_0228204c.unka00 = 0;
    return 0;
changed: /* End the event group once when a change interrupts either scan. */
    Ov020_EndEventGroup();
    return 1;
}
