#include "../game/ov020_effect_steps.h"
#include "../game/ov020_events.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_turn_view.h"

#define SLOT_PAIR(player, slot) ((u16)((u8)(player) | ((u8)(slot) << 8)))
#define COPY_AT(p, s) \
    ((u16)(Ov020_GetSlot(p, s)->card.player + (Ov020_GetSlot(p, s)->card.index << 1)))

extern void Ov020_QueueSetDuelFlag(int a, int b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02230d10(AttackSnapshot *snapshot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int func_ov020_021c292c(int player, int slot);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_022309cc(void);
extern void func_ov020_021d3e2c(int player, int index, int checkFlip, int card, int extra);
extern void func_ov020_021dba4c(int player, u16 card);
extern void func_ov020_0221ecfc(int event, u32 details);

int func_ov020_0222e8b4(int player) {
    int other = gOv020_Battle.other;
    u32 slots = SLOT_PAIR(gOv020_Battle.player, gOv020_Battle.slot) |
                (SLOT_PAIR(other, gOv020_Battle.otherSlot) << 16);
    int attackerId = Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.id;
    int targetId = Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->card.id;

    switch (data_ov020_0227fc6c.battleStepState) {
    case 0:
        Ov020_QueueSetDuelFlag(0, 1);
        Ov020_QueueCommand((u16)((gOv020_Battle.player ? 0x8000 : 0) | 0x1a), (u16)gOv020_Battle.slot, 1, 0);
        gOv020_Battle.revealedId = 0;
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 1:
        func_ov020_02230d10(&data_ov020_0227d610);
        if (Ov020_SlotHasEffect(player, 0xb, 0x15ff) != 0) {
            if (Ov020_GetSlotEffectValue(1 - player, 0xb, 0x15ff) == -1) {
                Ov020_QueueAddPlayerEffect(1 - player, 0x15ff, 1, (u16)(gOv020_Battle.direct == 0));
            }
            Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x15ff, 1, 0);
        }
        if (gOv020_Battle.shortRoute == 0 && func_ov020_021c292c(gOv020_Battle.player, gOv020_Battle.slot) != 0) {
            switch (attackerId) {
            case 0x1524:
            case 0x15e0:
            case 0x17d7:
            case 0x17d8:
            case 0x1829:
                if (gOv020_Battle.direct == 0) {
                    func_ov020_021de420(CARD_TRIGGER(0x200000, gOv020_Battle.player, gOv020_Battle.slot, attackerId),
                                        COPY_AT(gOv020_Battle.player, gOv020_Battle.slot), slots);
                }
                break;
            }
        }
        if (~((Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->flags >> 1) & 1) &
            (Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->faceUp &
             ~((Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->flags >> 5) & 1))) {
            switch (attackerId) {
            case 0x1419:
            case 0x14d6:
            case 0x1566:
            case 0x15d2:
                Ov020_QueueAddSlotEffect(gOv020_Battle.player, gOv020_Battle.slot, 0x14d6, 2, 0);
                break;
            case 0x1752:
                break;
            case 0x17df:
                if (gOv020_Battle.direct == 0 &&
                    Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->faceUp != 0 &&
                    Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->battlePosition != 0) {
                    func_ov020_021dbb4c(gOv020_Battle.player, (u16)attackerId, gOv020_Battle.slot);
                    Ov020_DestroySlotBySourceId(gOv020_Battle.other, gOv020_Battle.otherSlot, 1, attackerId);
                    data_ov020_0227fc6c.battleStep = 0xb;
                    data_ov020_0227fc6c.battleStepState = 0;
                    return 0;
                }
                break;
            }
        }
        if (gOv020_Battle.direct == 0 && gOv020_Battle.shortRoute == 0 &&
            func_ov020_021c292c(gOv020_Battle.other, gOv020_Battle.otherSlot) != 0) {
            switch (targetId) {
            case 0x1829:
                func_ov020_021de420(CARD_TRIGGER(0x200000, gOv020_Battle.other, gOv020_Battle.otherSlot, targetId),
                                    COPY_AT(gOv020_Battle.other, gOv020_Battle.otherSlot), slots);
                break;
            }
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 2:
        if (func_ov020_022309cc() != 0) {
            data_ov020_0227fc6c.battleStep = 0xb;
            data_ov020_0227fc6c.battleStepState = 0;
            return 0;
        }
        if (gOv020_Battle.direct == 0) {
            if (Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->faceUp == 0) {
                func_ov020_021d3e2c(gOv020_Battle.other, gOv020_Battle.otherSlot, 0, 0, 0);
                func_ov020_021dba4c(gOv020_Battle.other,
                                    (u16)Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->card.id);
                gOv020_Battle.revealedId = Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->card.id;
            }
            if (((Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->flags >> 5) & 1) == 0) {
                switch (targetId) {
                case 0x129c:
                    if (Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->battlePosition != 0) {
                        Ov020_QueueAddSlotEffect(gOv020_Battle.other, gOv020_Battle.otherSlot, (u16)targetId, 1, 0);
                    }
                    break;
                }
            }
        }
        if (gOv020_Battle.shortRoute != 0) {
            return 1;
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 3:
        if (gOv020_Battle.direct == 0 && gOv020_Battle.other != gOv020_Battle.player) {
            switch (Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->card.id) {
            case 0x1286:
            case 0x1370:
            case 0x1476:
                if (gOv020_Battle.revealedId == 0) {
                    break;
                }
                /* fall through */
            case 0x148a:
                func_ov020_021de420(CARD_TRIGGER(0x28200000, gOv020_Battle.other, gOv020_Battle.otherSlot, targetId),
                                    COPY_AT(gOv020_Battle.other, gOv020_Battle.otherSlot), slots);
                break;
            }
        }
        func_ov020_0221ecfc(0x14, slots);
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    }
    return 1;
}
