#include "game/ov020_player.h"
#include "game/ov020_shared.h"

typedef Ov020Player UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 unk0_9 : 1;
        u32 unk0_10 : 22;
    } bits;
    u32 raw;
} UnkEvent;

extern UnkCount gOv020_HandCounts[];
extern UnkPlayer gOv020_Duel[];
extern Ov020DuelView data_ov020_0228204c;
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountActiveMonstersOfIncludingBattle(int player, int cardId);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void Ov020_BeginEventGroup(void);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern int Card_IsMonster(int id);
extern int Card_GetAttack(int id);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern u32 Card_GetType(int id);
extern void func_ov020_021d52a4(int player, int handIndex, Ov020CardWord *record, int opposing);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void func_ov020_02229c48(int player);
extern void Ov020_EndEventGroup(void);
extern int Ov020_IsCardActiveAt(int player, int slot, int id);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int func_ov020_021dc4f0(int player, int count, int effect) {
    int i, j;
    int handIndex = gOv020_HandCounts[player & 1].unk0;
    int high = Ov020_SlotHasEffect(player, 11, 0x123b);
    int low = Ov020_SlotHasEffect(player, 11, 0x188c);
    int show = Ov020_SlotHasEffect(player, 11, 0x18d5);
    int discard = effect == 0x1209;
    int discarded;
    int reveal = show | (low | (discard | high));
    discarded = 0;

    if (count <= 0) {
        return 0;
    }
    if (data_ov020_0228204c.phase && Ov020_CountActiveMonstersOfIncludingBattle(1 - player, 0x178b)) {
        Ov020_QueueShowActiveCardEffects(1 - player, 0x178b);
        return 0;
    }
    Ov020_BeginEventGroup();
    for (i = 0; i < count; i++) {
        Ov020CardWord *card = &gOv020_Duel[player & 1].deck[i];
        UnkEvent event;

        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x53), 1, 1, 0);
        event.bits.player = player;
        event.bits.unk0_9 = effect != 0;
        event.bits.copy = card->player + (card->index << 1);
        func_ov020_02220e5c(0x19, event.raw);
        if (reveal) {
            int id = card->id;
            func_ov020_021ddb08(player, (u16)id);
            Ov020_QueueShowHandCard(player, card->player + (card->index << 1));
            if (high && Card_IsMonster(id) && Card_GetAttack(id) >= 1500) {
                Ov020_QueueAddPlayerEffect(player, 0x123b, 2, (u16)(card->player + (card->index << 1)));
            }
            if (low && Card_IsMonster(id) && Card_GetAttack(id) <= 1500) {
                Ov020_QueueAddPlayerEffect(player, 0x188c, 2, (u16)(card->player + (card->index << 1)));
            }
            if (discard && Card_GetType(id) == 0x16) {
                func_ov020_021d52a4(player, handIndex, card, 1);
                discarded = 1;
                continue;
            }
        }
        switch (card->id) {
        case 0x12a1:
            if (Ov020_SlotHasEffectValue(player, 11, 0x12a1, card->player + (card->index << 1)) &&
                !func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0x32500000 | (card->id & 0xffff),
                                     (u16)(card->player + (card->index << 1)), event.raw)) {
                Ov020_QueueUpdateEffectNodeToClear(player, 11, 0x12a1, card->player + (card->index << 1));
            }
            break;
        case 0x17cc:
            if (effect) {
                func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0x32500000 | (card->id & 0xffff),
                                    (u16)(card->player + (card->index << 1)), event.raw);
            }
            break;
        }
        handIndex++;
    }
    func_ov020_02229c48(player);
    Ov020_EndEventGroup();
    if (discarded) {
        Ov020_BeginEventGroup();
        Ov020_EndEventGroup();
    }
    for (i = 5; i < 10; i++) {
        if (Ov020_IsCardActiveAt(1 - player, i, 0x1353)) {
            UnkEvent event;
            event.bits.player = player;
            event.bits.unk0_9 = 1;
            event.bits.copy = 0;
            func_ov020_021e04ec((((u32)(1 - player) << 31) & 0x80000000) | 0x32200000 |
                                (((u32)i << 16) & 0x1f0000) | (Ov020_GetSlot(1 - player, i)->card.id & 0xffff),
                                (u16)(Ov020_GetSlot(1 - player, i)->card.player +
                                      (Ov020_GetSlot(1 - player, i)->card.index << 1)), event.raw);
        }
    }
    if (effect) {
        for (i = 0; i < 2; i++) {
            for (j = 5; j < 10; j++) {
                if (Ov020_GetSlot(i, j)->card.id == 0x1802 && Ov020_GetSlot(i, j)->faceUp) {
                    Ov020_QueueAddSlotEffect(i, j, 0x1802, 1, (u16)(player + (count << 1)));
                }
            }
        }
    }
    if (!data_ov020_0228204c.phase && data_ov020_0228204c.turnPlayer == player) {
        for (i = 5; i < 10; i++) {
            if (Ov020_IsCardActiveAt(player, i, 0x16cd) && !((Ov020_GetSlot(player, i)->flags >> 4) & 1)) {
                if (func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0x200000 |
                                        (((u32)i << 16) & 0x1f0000) | 0x16cd,
                                        (u16)(Ov020_GetSlot(player, i)->card.player +
                                              (Ov020_GetSlot(player, i)->card.index << 1)), 0)) {
                    Ov020_QueueSetSlotFlag(player, i, 4, 1);
                }
            }
        }
    }
    for (i = 0; i <= 4; i++) {
        if (Ov020_IsCardActiveAt(1 - player, i, 0x1817)) {
            func_ov020_021e04ec((((u32)(1 - player) << 31) & 0x80000000) | 0x32200000 |
                                (((u32)i << 16) & 0x1f0000) | 0x1817,
                                (u16)(Ov020_GetSlot(1 - player, i)->card.player +
                                      (Ov020_GetSlot(1 - player, i)->card.index << 1)), 0);
        }
    }
    return 1;
}
