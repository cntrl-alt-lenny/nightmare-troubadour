#include "game/ov020_slot_stats.h"
#include "game/ov020_slot_effects.h"
#include "game/ov020_duel.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

#define PLAYER_BIT(player) (((player) << 31) & 0x80000000)

extern void func_ov020_02220e5c(int event, u32 details);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp, int battlePosition);
extern void Ov020_QueueLinkSlots(int player, u16 source, u16 target, int kind);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int Card_IsMonster(int id);
extern unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);

int func_ov020_0222d9a8(int turnPlayer) {
    int mask;
    int i;
    int player;
    int slot;
    int id;

    switch (data_ov020_0228204c.battleStepState) {
    case 0:
        func_ov020_02220e5c(0x17, 0);
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 1:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.turnPlayer ^ i;
            for (slot = 0; slot < 5; slot++) {
                id = Ov020_GetSlot(player, slot)->card.id;
                if (id == 0x1419 || id == 0x1566 || id == 0x15d2) {
                    if ((~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                         (Ov020_GetSlot(player, slot)->faceUp &
                          ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) != 0 &&
                        Ov020_SlotHasEffect(player, slot, 0x14d6) != 0 &&
                        Ov020_GetSlot(player, slot)->battlePosition == 0) {
                        Ov020_QueueRemoveSlotEffect(player, slot, 0x14d6, 1);
                        func_ov020_021ddc08(player, id, slot);
                        func_ov020_021d5df0(player, slot, 0, 0, 0);
                        Ov020_QueueAddSlotEffect(player, slot, 0x1419, 0x22, 0);
                    }
                }
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 2:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.turnPlayer ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_SlotHasEffect(player, slot, 0x1392) != 0) {
                    Ov020_QueueShowCardEffect(player, 0x1392);
                    Ov020_DestroySlotBySourceId(player, slot, 1, 0x1392);
                }
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 3:
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < 5; slot++) {
                u16 cardId = Ov020_GetSlot(player, slot)->card.id;

                if (cardId == 0x12a6 && Ov020_GetSlot(player, slot)->faceUp != 0) {
                    int value = Ov020_GetSlotEffectValue(player, slot, 0x12a6);

                    if (value >= 0) {
                        int owner = ((u16)value >> 8) & 0xff;
                        int zone = Ov020_FindFreeSpellZone(owner);
                        int copy = value & 0xff;
                        u32 found = Ov020_FindCard(copy);
                        int foundPlayer = found & 0xff;

                        if (zone >= 0 && (((u16)found >> 8) & 0xff) == 0xe) {
                            func_ov020_021ddc08(player, cardId, slot);
                            Ov020_QueueMoveCopyToSlot(foundPlayer, 0xe, copy, owner, zone, 1, 0);
                            Ov020_QueueLinkSlots(owner, (u8)owner | ((u8)zone << 8), (u8)player | ((u8)slot << 8), 0xc);
                            Ov020_QueueRemoveSlotEffect(player, slot, 0x12a6, 0);
                            return 0;
                        }
                    }
                }
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 4:
        for (player = 0; player < 2; player++) {
            if (Ov020_SlotHasEffect(player, 0xb, 0x1415) != 0) {
                if (func_ov020_021e04ec(PLAYER_BIT(player) | 0x500000 | 0x1415, 0, 0) == 0) {
                    Ov020_QueueRemoveSlotEffect(player, 0xb, 0x1415, 0);
                }
                return 0;
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 5:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.turnPlayer ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_GetSlot(player, slot)->card.id != 0) {
                    Ov020_QueueRemoveSlotEffect(player, slot, 0x12e2, 1);
                }
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 6:
        mask = 0;
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.turnPlayer ^ i;
            for (slot = 0; slot < 5; slot++) {
                id = Ov020_GetSlot(player, slot)->card.id;
                if (id != 0 && Card_IsMonster(id) == 0 && Ov020_IsTrapMonster(player, slot) == 0 &&
                    Ov020_SlotHasEffect(player, slot, 0x1362) != 0) {
                    mask |= 1 << (player * 16 + slot);
                }
            }
        }
        Ov020_DestroySlotsBySourceCardId(1 - turnPlayer, 0x1362, mask);
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 7:
        if (Ov020_SlotHasEffect(turnPlayer, 0xb, 0x1512) != 0) {
            int mask = 0;

            for (i = 0; i < 2; i++) {
                player = data_ov020_0228204c.turnPlayer ^ i;
                for (slot = 0; slot < 5; slot++) {
                    if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                        Ov020_SlotHasEffect(player, slot, 0x1512) != 0) {
                        mask |= 1 << (player * 16 + slot);
                    }
                }
            }
            if (mask != 0) {
                Ov020_QueueShowCardEffect(turnPlayer, 0x1512);
                Ov020_DestroySlotsBySourceCardId(turnPlayer, 0x1512, mask);
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 8:
        player = 1 - turnPlayer;
        i = 0;
        if (i < gOv020_Duel_GraveCount[player & 1].value) {
            do {
                if (gOv020_Duel.players[player & 1].grave[i].id == 0x1571) {
                    if (func_ov020_021e04ec(PLAYER_BIT(player) | 0x4e0000 | 0x1571,
                            (u16)(gOv020_Duel.players[player & 1].grave[i].player +
                                  gOv020_Duel.players[player & 1].grave[i].index * 2), 0) != 0) {
                        return 0;
                    }
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].graveCount);
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    }
    Ov020_QueueRemoveSlotEffect(turnPlayer, 0xb, 0x1469, 1);
    if (Ov020_SlotHasEffect(turnPlayer, 0xb, 0x11ed) != 0) {
        Ov020_QueueRemoveSlotEffect(turnPlayer, 0xb, 0x11ed, 1);
        data_ov020_0228204c.battleStep = 0;
        data_ov020_0228204c.battleStepState = 0;
        return 0;
    }
    return 1;
}
