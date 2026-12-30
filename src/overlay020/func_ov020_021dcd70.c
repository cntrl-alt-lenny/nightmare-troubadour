#include "game/ov020_battle.h"
#include "game/ov020_shared.h"

typedef struct {
    int unk0;
    u8 pad4[0x28 - 4];
} Unk_0227f964;

typedef struct {
    u32 amount : 16;
    u32 source : 1;
    u32 slot : 4;
    u32 target : 1;
    u32 targetSlot : 4;
    u32 direct : 1;
    u32 unk0_27 : 5;
} BattleDamageEvent;

extern Unk_0227f964 data_ov020_0227f950[];
extern Ov020DuelView data_ov020_0228204c;
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int Ov020_IsCardActiveAt(int player, int slot, int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot);
extern u32 Card_GetType(int id);
extern u16 func_ov020_021bc6d8(int player, int slot, int requireActive);
extern u16 Ov020_GetCaptureSource(int player, int slot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);
extern void func_ov020_02220e5c(int event, u32 details);

void func_ov020_021dcd70(Ov020BattleDamage *damage) {
    int i, slot, j, k, side;
    BattleDamageEvent event;
    int target = damage->target;
    int id = Ov020_GetSlot(damage->source, damage->slot)->card.id;
    int link;

    if (damage->amount == 0) {
        return;
    }
    event.amount = damage->amount > 0xffff ? 0xffff : damage->amount;
    event.source = damage->source;
    event.slot = damage->slot;
    event.target = damage->target;
    event.targetSlot = damage->targetSlot;
    event.direct = gOv020_Battle.direct;
    Ov020_QueueCommand((target ? 0x8000 : 0) | 0x24, event.amount, 1, id);

    if (event.source != event.target) {
        switch (id) {
        case 0x1596:
        case 0x1598:
            if (!gOv020_Battle.direct) {
                break;
            }
        case 0x1018:
        case 0x1082:
        case 0x11b1:
        case 0x12a7:
        case 0x139f:
        case 0x13b2:
        case 0x1480:
        case 0x14ff:
        case 0x1501:
        case 0x1504:
        case 0x1506:
        case 0x1522:
        case 0x1531:
        case 0x1532:
        case 0x1563:
        case 0x1564:
        case 0x161e:
        case 0x1656:
        case 0x1685:
        case 0x1686:
        case 0x168b:
        case 0x16bd:
        case 0x178a:
        case 0x178c:
            func_ov020_021e04ec((((u32)damage->source << 31) & 0x80000000) | 0x1e200000 |
                                (((u32)damage->slot << 16) & 0x1f0000) | (id & 0xffff),
                                (u16)(Ov020_GetSlot(damage->source, damage->slot)->card.player +
                                      (Ov020_GetSlot(damage->source, damage->slot)->card.index << 1)), *(u32 *)&event);
            break;
        case 0xfcb:
            if (!event.direct && data_ov020_0227f950[1 - damage->source].unk0) {
                for (i = 5; i < 10; i++) {
                    if (Ov020_IsCardActiveAt(1 - target, i, 0x187d)) {
                        func_ov020_021e04ec((((u32)(1 - target) << 31) & 0x80000000) | 0x1e200000 |
                                            (((u32)i << 16) & 0x1f0000) | (Ov020_GetSlot(1 - target, i)->card.id & 0xffff),
                                            (u16)(Ov020_GetSlot(1 - target, i)->card.player +
                                                  (Ov020_GetSlot(1 - target, i)->card.index << 1)), *(u32 *)&event);
                    }
                }
            }
            break;
        }

        for (i = 5; i < 10; i++) {
            if (Ov020_IsCardActiveAt(1 - target, i, 0x130c)) {
                func_ov020_021e04ec((((u32)(1 - target) << 31) & 0x80000000) | 0x1e200000 |
                                    (((u32)i << 16) & 0x1f0000) | (Ov020_GetSlot(1 - target, i)->card.id & 0xffff),
                                    (u16)(Ov020_GetSlot(1 - target, i)->card.player +
                                          (Ov020_GetSlot(1 - target, i)->card.index << 1)), *(u32 *)&event);
            }
        }
        for (i = 5; i < 10; i++) {
            if (Ov020_IsCardActiveAt(1 - target, i, 0x1720)) {
                func_ov020_021e04ec((((u32)(1 - target) << 31) & 0x80000000) | 0x1e200000 |
                                    (((u32)i << 16) & 0x1f0000) | (Ov020_GetSlot(1 - target, i)->card.id & 0xffff),
                                    (u16)(Ov020_GetSlot(1 - target, i)->card.player +
                                          (Ov020_GetSlot(1 - target, i)->card.index << 1)), *(u32 *)&event);
            }
        }
    }
    if (Ov020_SlotHasEffectValue(damage->source, damage->slot, 0x1511, event.target)) {
        func_ov020_021e04ec((((u32)event.source << 31) & 0x80000000) | 0x1e501511, 0, *(u32 *)&event);
    }
    for (i = 5; i < 10; i++) {
        if (Ov020_IsCardActiveAt(1 - target, i, 0x14ed) &&
            Ov020_HasAttachmentFromSlot(1 - target, i, damage->source, damage->slot)) {
            func_ov020_021e04ec((((u32)(1 - target) << 31) & 0x80000000) | 0x1e200000 |
                                (((u32)i << 16) & 0x1f0000) | (Ov020_GetSlot(1 - target, i)->card.id & 0xffff),
                                (u16)(Ov020_GetSlot(1 - target, i)->card.player +
                                      (Ov020_GetSlot(1 - target, i)->card.index << 1)), *(u32 *)&event);
        }
    }
    if (Card_GetType(id) == 0xb) {
        for (i = 5; i < 10; i++) {
            if (Ov020_IsCardActiveAt(1 - target, i, 0x187b)) {
                func_ov020_021e04ec((((u32)(1 - target) << 31) & 0x80000000) | 0x1e200000 |
                                    (((u32)i << 16) & 0x1f0000) | (Ov020_GetSlot(1 - target, i)->card.id & 0xffff),
                                    (u16)(Ov020_GetSlot(1 - target, i)->card.player +
                                          (Ov020_GetSlot(1 - target, i)->card.index << 1)), *(u32 *)&event);
            }
        }
    }

    link = func_ov020_021bc6d8(damage->source, damage->slot, 1);
    if (link != 0xffff) {
        int player = link & 0xff;
        int slot = (link >> 8) & 0xff;
        int cardId = Ov020_GetSlot(player, slot)->card.id;
        switch (cardId) {
        case 0x15d6:
        case 0x15d7:
            if (player != event.target) {
                func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0x1e200000 |
                                    (((u32)slot << 16) & 0x1f0000) | (Ov020_GetSlot(player, slot)->card.id & 0xffff),
                                    (u16)(Ov020_GetSlot(player, slot)->card.player +
                                          (Ov020_GetSlot(player, slot)->card.index << 1)), *(u32 *)&event);
            }
            break;
        }
    }

    if (!((Ov020_GetSlot(damage->target, damage->targetSlot)->flags >> 5) & 1) &&
        Ov020_GetSlot(damage->target, damage->targetSlot)->card.id == 0x1281 &&
        Ov020_GetCaptureSource(damage->target, damage->targetSlot) != 0xffff) {
        func_ov020_021ddc08(damage->target, Ov020_GetSlot(damage->target, damage->targetSlot)->card.id,
                            damage->targetSlot);
        Ov020_QueueLoseLifePointsByEffect(1 - damage->target, event.amount, 1, 0x1281);
    }
    if (gOv020_Battle.direct) {
        for (j = 0; j < 2; j++) {
            i = data_ov020_0228204c.turnPlayer ^ j;
            for (slot = 5; slot < 10; slot++) {
                if (Ov020_IsCardActiveAt(i, slot, 0x17b5)) {
                    func_ov020_021e04ec((((u32)i << 31) & 0x80000000) | 0x1e200000 |
                                        (((u32)slot << 16) & 0x1f0000) | 0x17b5,
                                        (u16)(Ov020_GetSlot(i, slot)->card.player +
                                              (Ov020_GetSlot(i, slot)->card.index << 1)), *(u32 *)&event);
                }
            }
        }
    }
    for (side = 0; side < 2; side++) {
        i = data_ov020_0228204c.turnPlayer ^ side;
        for (k = 5; k < 10; k++) {
            if (Ov020_IsCardActiveAt(i, k, 0x171e)) {
                func_ov020_021e04ec((((u32)i << 31) & 0x80000000) | 0x1e200000 |
                                    (((u32)k << 16) & 0x1f0000) | 0x171e,
                                    (u16)(Ov020_GetSlot(i, k)->card.player +
                                          (Ov020_GetSlot(i, k)->card.index << 1)), *(u32 *)&event);
            }
        }
    }
    func_ov020_02220e5c(0xf, *(u32 *)&event);
}
