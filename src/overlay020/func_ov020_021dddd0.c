#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

typedef struct {
    Ov020EffectChain chain;
    u16 unk82;
} Unk_02280674;

typedef struct {
    u16 player : 1;
    u16 slot : 5;
    u16 unk0_6 : 10;
    u8 pad2[0x16];
} UnkLinkLocation;

typedef Ov020_02282a4c Unk_02282a4c;

extern Unk_02280674 data_ov020_02280674;
extern Ov020Effect data_ov020_02280574[];
extern UnkLinkLocation data_ov020_02280576[];
extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_QueueWait(int threshold);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);
extern int func_ov020_021ee094(Ov020Effect *self);
extern void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern u32 Card_GetType(int id);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern u16 func_ov020_021bc854(int player, int slot, int sourceId, int requireActive);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int Ov020_IsSlotProhibited(int player, int slot);
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);
extern void func_ov020_021d5ee8(int player, int index, int checkFlip, int card, int extra);
extern void Ov020_RequestDieRoll(int player, int slot);
extern int Ov020_MatchesArchfiendDieRoll(int id, int roll);
extern int Card_IsArchfiend(int id);
extern int Card_IsMonster(int id);
extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_QueueShowCardEffect(int player, u16 cardId);
extern int func_ov020_021eec30(Ov020Effect *effect);
extern int Ov020_IsRemoteEffect(Ov020Effect *self);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);
extern int func_ov020_0222b630(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021dfd10(Ov020Effect *effect);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Card_GetSpellCounterLimit(int card);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);
extern int func_ov020_022285e0(void);
extern int func_ov020_021ba614(void);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int func_0202a61c(int card);

int func_ov020_021dddd0(void) {
    int i;
    const u16 *count = &data_ov020_02280674.chain.count;
    int index = *count - 1;
    Ov020Effect *effect = &data_ov020_02280574[index];
    Ov020Effect *previous = *count > 1
        ? &data_ov020_02280574[*count - 2] : 0;
    int player, slot, id;
    int location;

    switch (gOv020_Chain.resolveState) {
    case 0:
        gOv020_Chain.eventCount = 0;
        gOv020_Chain.awaitingReply = 0;
        if (data_ov020_02280674.chain.count < 2) {
            gOv020_Chain.resolveState += 2;
            return 1;
        }
        Ov020_QueueWait(30);
        gOv020_Chain.resolveState++;
        return 1;
    case 1: {
        int p = data_ov020_02280576[index].player;
        int area = data_ov020_02280576[index].slot;
        Ov020_QueueCommand((u16)((p ? 0x8000 : 0) | 0x12), (u16)area, (u16)(index + 1), 0);
        gOv020_Chain.resolveState++;
        return 1;
    }
    case 2:
        if (data_ov020_0228204c.linked) {
            Ov020_SendShortLinkMessage(0x13, (u16)index, 0, 0);
        }
        gOv020_Chain.unk590 = data_ov020_02280674.chain.count - 1;
        gOv020_Chain.resolveState++;
    case 3:
        if (func_ov020_021ee094(effect)) {
            effect->effectNegated = 1;
        }
        if (effect->effectNegated) {
            Ov020_DisableSlotCopyAndShowNegation(effect->player, effect->slot, effect->copy);
        }
        gOv020_Chain.resolveState++;
        data_ov020_02282a4c.unk6c = 0;
        gOv020_Chain.targetIndex = 0;
        gOv020_Chain.dieAttempt = 0;
        return 1;
    case 4:
        if (effect->activationNegated || !effect->effectNegated) {
            if (effect->category == 2 ||
                effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                    Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
                gOv020_Chain.resolveState++;
                return 1;
            }
        }
        while (gOv020_Chain.targetIndex < effect->targetCount) {
            if (Ov020_IsTargetStillThere(effect, gOv020_Chain.targetIndex, &location)) {
                player = (u8)location;
                slot = (u8)((u16)location >> 8);
                id = Ov020_GetSlot(player, slot)->card.id;
                Ov020_GetSlot(player, slot);
                Ov020_GetSlot(player, slot);
                if (slot <= 4 && Ov020_EffectStillFitsSlot(effect, player, slot)) {
                    if (gOv020_Chain.dieAttempt == 0) {
                        if (Card_GetType(effect->id) == 0x16 && func_ov020_021bce70(player, slot, 0x1660)) {
                            int source = func_ov020_021bc854(player, slot, 0x1660, 1);
                            func_ov020_021ddc08((u8)source, 0x1660, (u8)((u16)source >> 8));
                            effect->effectNegated = 1;
                            Ov020_DisableSlotCopyAndShowNegation(effect->player, effect->slot, effect->copy);
                            if (effect->slot <= 10) {
                                Ov020_DestroySlotBySourceId(effect->player, effect->slot, effect->player != player, 0x1660);
                            }
                            gOv020_Chain.resolveState++;
                            return 1;
                        }
                        switch (id) {
                        case 0x129c:
                            if (Card_GetType(effect->id) == 0x16 && effect->targetCount == 1 &&
                                !Ov020_GetSlot(player, slot)->faceUp && !Ov020_IsSlotProhibited(player, slot)) {
                                if (!Ov020_GetSlot(player, slot)->battlePosition) {
                                    func_ov020_021d5df0(player, slot, 0, 0, 0);
                                }
                                func_ov020_021d5ee8(player, slot, 0, 0, 0);
                                effect->sendToGrave = effect->effectNegated = effect->activationNegated = 1;
                                func_ov020_021ddc08(player, (u16)id, slot);
                                Ov020_DisableSlotCopyAndShowNegation(effect->player, effect->slot, effect->copy);
                                gOv020_Chain.resolveState++;
                                return 1;
                            }
                            break;
                        case 0x168c:
                        case 0x168d:
                        case 0x168f:
                        case 0x1690:
                        case 0x1691:
                        case 0x1692:
                            if ((~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                                 (Ov020_GetSlot(player, slot)->faceUp & ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) &&
                                effect->player != player) {
                                if (data_ov020_02282a4c.unk6c == 0) {
                                    func_ov020_021ddc08(player, (u16)id, slot);
                                    Ov020_RequestDieRoll(player, slot);
                                    return 1;
                                }
                                if (Ov020_MatchesArchfiendDieRoll(id, data_ov020_02282a4c.unk6c)) {
                                    effect->effectNegated = 1;
                                    Ov020_DisableSlotCopyAndShowNegation(effect->player, effect->slot, effect->copy);
                                    if (effect->slot <= 10) {
                                        Ov020_DestroySlotBySourceId(effect->player, effect->slot, effect->player != player, id);
                                    }
                                    gOv020_Chain.resolveState++;
                                    return 1;
                                }
                                data_ov020_02282a4c.unk6c = 0;
                            }
                            break;
                        }
                        if (effect->player != player && Card_IsArchfiend(id) && Card_IsMonster(id) &&
                            Ov020_GetSlot(player, slot)->faceUp && func_ov020_021c45c8(player, 0x168e)) {
                            Ov020_QueueShowCardEffect(player, (u16)id);
                            gOv020_Chain.dieAttempt++;
                            return 1;
                        }
                    } else if (gOv020_Chain.dieAttempt <= func_ov020_021c45c8(player, 0x168e)) {
                        if (data_ov020_02282a4c.unk6c == 0) {
                            Ov020_RequestDieRoll(player, slot);
                            return 1;
                        }
                        if (Ov020_MatchesArchfiendDieRoll(0x168e, data_ov020_02282a4c.unk6c)) {
                            effect->effectNegated = 1;
                            Ov020_DisableSlotCopyAndShowNegation(effect->player, effect->slot, effect->copy);
                            if (effect->slot <= 10) {
                                Ov020_DestroySlotBySourceId(effect->player, effect->slot, effect->player != player, id);
                            }
                            gOv020_Chain.resolveState++;
                            return 1;
                        }
                        data_ov020_02282a4c.unk6c = 0;
                        gOv020_Chain.dieAttempt++;
                        return 1;
                    }
                }
            }
            gOv020_Chain.dieAttempt = 0;
            gOv020_Chain.targetIndex++;
        }
        gOv020_Chain.resolveState++;
        return 1;
    case 5:
        if (!func_ov020_021eec30(effect)) {
            gOv020_Chain.resolveState = 7;
            return 1;
        }
        gOv020_Chain.effect = effect;
        gOv020_Chain.resolveResult = 0x80;
        gOv020_Chain.targetIndex = 0;
        gOv020_Chain.dieAttempt = 0;
        if (Ov020_IsRemoteEffect(effect)) {
            u16 payload[25];
            int bytes = 0;
            payload[0] = data_ov020_02280674.chain.count;
            Ov020_CopyDuelBytes(&payload[1], effect, sizeof(*effect));
            bytes += 0x1a;
            if (data_ov020_02280674.chain.count > 1) {
                Ov020_CopyDuelBytes((u8 *)payload + bytes, previous, sizeof(*previous));
                bytes += sizeof(*previous);
            }
            Ov020_SendLinkMessage(0x17, -1, payload, bytes);
        }
        gOv020_Chain.resolveState++;
        return 1;
    case 6:
        if (!Ov020_IsRemoteEffect(effect)) {
            gOv020_Chain.resolveResult = func_ov020_0222b630(effect, previous);
        }
        if (!gOv020_Chain.resolveResult) {
            gOv020_Chain.resolveState++;
        }
        return 1;
    case 7:
        if (effect->slot <= 10 && Ov020_GetSlot(effect->player, effect->slot)->card.id &&
            func_ov020_021dfd10(effect)) {
            Ov020_QueueSetSlotFlag(effect->player, effect->slot, 2, 1);
        }
        if (!effect->activationNegated && Card_GetType(effect->id) == 0x16 && effect->category == 0) {
            for (i = 0; i < 2; i++) {
                player = data_ov020_0228204c.turnPlayer ^ i;
                for (slot = 0; slot <= 10; slot++) {
                    id = Ov020_GetSlot(player, slot)->card.id;
                    if (id && (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                               (Ov020_GetSlot(player, slot)->faceUp & ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) &&
                        Ov020_GetSlotSpellCounterCount(player, slot) < Card_GetSpellCounterLimit(id) &&
                        Ov020_SlotHasEffectValue(player, slot, 0x161a, effect->copy)) {
                        Ov020_QueueChangeCappedCounters(player, slot, 1);
                        if (Ov020_GetSlot(player, slot)->card.id == 0x16de &&
                            Ov020_GetSlotSpellCounterCount(player, slot) + 1 == 4) {
                            Ov020_QueueAddSlotEffect(player, slot, 0x16de, 3, effect->player);
                        }
                    }
                }
            }
        }
        if (!effect->activationNegated && effect->choiceCount) {
            for (i = 0; i < 2; i++) {
                player = data_ov020_0228204c.turnPlayer ^ i;
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_GetSlot(player, slot)->card.id && Ov020_GetSlot(player, slot)->faceUp &&
                        Ov020_SlotHasEffectValue(player, slot, 0x1596, effect->copy)) {
                        Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                    }
                }
            }
        }
        if (!effect->activationNegated && effect->slot <= 10 && !effect->category &&
            Ov020_SlotHasEffectValue(effect->player, 11, 0x1379, effect->copy)) {
            Ov020_QueueShowCardEffect(effect->player, 0x1379);
            Ov020_QueueLoseLifePointsByEffect(effect->player, 2000, 0, 0x1379);
        }
        gOv020_Chain.resolveState = 100;
        return 1;
    case 100:
        if (effect->slot <= 10 && ((Ov020_GetSlot(effect->player, effect->slot)->flags >> 1) & 1)) {
            Ov020_QueueCommand((u16)((effect->player ? 0x8000 : 0) | 0x38), effect->slot, 0, 0);
            return 1;
        }
        if (func_ov020_022285e0()) {
            return 1;
        }
        gOv020_Chain.resolveState++;
        return 1;
    case 101:
        func_ov020_021ba614();
        data_ov020_02280674.chain.count--;
        if (data_ov020_02280674.chain.count) {
            gOv020_Chain.resolveState = 1;
            return 1;
        }
        gOv020_Chain.resolveState++;
    case 102:
        gOv020_Chain.suppressEvents = 1;
        for (int j = data_ov020_02280674.unk82 - 1; j >= 0; j--) {
            Ov020Effect *link = &data_ov020_02280574[j];
            if (link->slot <= 10 && Ov020_GetSlot(link->player, link->slot)->card.id &&
                ((Ov020_GetSlot(link->player, link->slot)->flags >> 2) & 1)) {
                Ov020_SendSlotToGrave(link, link->player, link->slot);
            }
        }
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot <= 10; slot++) {
                switch (Ov020_GetSlot(player, slot)->card.id) {
                case 0x1596:
                case 0x1598:
                    Ov020_QueueRemoveSlotEffect(player, slot, 0x1596, 1);
                    break;
                default:
                    if (func_0202a61c(Ov020_GetSlot(player, slot)->card.id)) {
                        Ov020_QueueRemoveSlotEffect(player, slot, 0x161a, 1);
                    }
                    break;
                }
            }
        }
        gOv020_Chain.resolveState++;
        return 1;
    case 103:
        if (func_ov020_022285e0()) {
            return 1;
        }
        gOv020_Chain.suppressEvents = 0;
        gOv020_Chain.resolveState++;
        return 1;
    default:
        gOv020_Chain.resolving = 0;
        return 1;
    }
}
