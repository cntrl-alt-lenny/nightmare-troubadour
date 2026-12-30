#include "../game/ov020_effect_steps.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern void func_ov020_021d3d34(int a, int b, int c, int d, int unused);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int Ov020_ReturnSlotToDeckBySourceId(int player, int slot, int opposingEffect, u16 sourceCardId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_IsLastTurnBattle(void);
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int func_ov020_021bf8cc(int player, int slot, int mode);
extern int func_ov020_02255320(int kind, int a, int b, int c);

int func_ov020_0222c09c(int player) {
    int opponent = gOv020_Battle.other;
    Ov020BattleCard *own = &data_ov020_0227d568[player];
    Ov020BattleCard *other = &data_ov020_0227d568[1 - player];

    switch (data_ov020_0227fc6c.battleStepState) {
    case 0:
        if (Ov020_GetSlot(player, gOv020_Battle.slot)->card.id == 0x14d6 &&
            Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x14d6)) {
            Ov020_QueueRemoveSlotEffect(player, gOv020_Battle.slot, 0x14d6, 0);
            if (Ov020_GetSlot(player, gOv020_Battle.slot)->battlePosition == 0) {
                func_ov020_021dbb4c(player, own->id, gOv020_Battle.slot);
                func_ov020_021d3d34(player, gOv020_Battle.slot, 0, 0, 0x14d6);
            }
        }
        if (Ov020_SlotHasEffect(opponent, gOv020_Battle.otherSlot, 0x129c)) {
            Ov020_QueueRemoveSlotEffect(opponent, gOv020_Battle.otherSlot, 0x129c, 0);
            if (Ov020_GetSlot(opponent, gOv020_Battle.otherSlot)->battlePosition != 0) {
                func_ov020_021dbb4c(opponent, other->id, gOv020_Battle.otherSlot);
                func_ov020_021d3d34(opponent, gOv020_Battle.otherSlot, 0, 0, 0x129c);
            }
        }
        if (Ov020_SlotHasEffect(opponent, gOv020_Battle.otherSlot, 0x170d)) {
            Ov020_QueueShowCardEffect(player, 0x170d);
            Ov020_DestroySlotBySourceId(opponent, gOv020_Battle.otherSlot, 1, 0x170d);
        }
        if (Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x170d)) {
            Ov020_QueueShowCardEffect(opponent, 0x170d);
            Ov020_DestroySlotBySourceId(player, gOv020_Battle.slot, 1, 0x170d);
        }
        if (Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x1749)) {
            func_ov020_021dbb4c(opponent, other->id, gOv020_Battle.otherSlot);
            Ov020_ReturnSlotToDeckBySourceId(player, gOv020_Battle.slot, 1, 0x1749);
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 1:
        Ov020_QueueCommand(0x1d, 0, 0, 0);
        if (Ov020_IsLastTurnBattle()) {
            data_ov020_0227fc6c.battleStep = 0xc;
            data_ov020_0227fc6c.battleStepState = 0;
            data_ov020_0227fc6c.unk9f4 = 0;
            return 0;
        }
        if (Ov020_SlotHasEffectKind(player, gOv020_Battle.slot, 0x16cb, 4) &&
            !((Ov020_GetSlot(player, gOv020_Battle.slot)->flags >> 22) & 1) &&
            func_ov020_021bf8cc(player, gOv020_Battle.slot, 1)) {
            Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x16cb, 4, 0);
            data_ov020_0227fc6c.battleStep = 2;
            data_ov020_0227fc6c.battleStepState = 0;
            gOv020_Battle.replay = 1;
            func_ov020_02255320(0xb, gOv020_Battle.slot, 1 - gOv020_Battle.player, -1);
            return 0;
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    default:
        data_ov020_0227fc6c.battleStep = 1;
        data_ov020_0227fc6c.battleStepState = 0;
        return 0;
    }
}
