#include "../game/ov020_shared.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_turn_view.h"

extern Ov020Effect data_ov020_0227e194[];

extern int func_ov020_021b8574(void);
extern int func_ov020_02228a00(void);
extern void func_ov020_0221ec3c(int kind);
extern int func_ov020_021ddeac(Ov020Effect *effect);
extern void func_ov020_021dbb00(int player, int area, u16 cardId, int index);
extern u32 Card_GetType(int id);
extern int func_0202a474(int id);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern int func_ov020_022295e8(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_0222955c(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);
extern void Ov020_QueueGainLifePoints(int side, int amount);
extern void func_ov020_021b8afc(Ov020Effect *effect);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_02226480(void);
extern int func_ov020_021dde14(Ov020Effect *effect);
extern int func_ov020_021dd840(Ov020Effect *effect, int player);

int func_ov020_021dcd8c(void) {
    Ov020Effect *effect = &data_ov020_0227e194[gOv020_Chain.unk494];
    Ov020Effect *previous = gOv020_Chain.unk494 > 0
            ? &data_ov020_0227e194[gOv020_Chain.unk494 - 1] : 0;
    Ov020Effect *last = &data_ov020_0227e194[data_ov020_0227e294.count - 1];

    switch (gOv020_Chain.buildState) {
    case 0:
        if (func_ov020_021b8574()) {
            return 1;
        }
        if (func_ov020_02228a00()) {
            return 1;
        }
        gOv020_Chain.unk494 = 0;
        gOv020_Chain.suppressEvents = 1;
        data_ov020_0227e294.unk82 = 0;
        gOv020_Chain.unk590 = 0;
        func_ov020_0221ec3c(0);
        gOv020_Chain.buildState++;
        return 1;
    case 1:
        if (func_ov020_021ddeac(effect)) {
            func_ov020_021dbb00(effect->player, effect->slot, effect->id, effect->copy);
        }
        if (Card_GetType(effect->id) == 0x16 && effect->category == 0) {
            int player;
            int slot;

            for (player = 0; player < 2; player++) {
                for (slot = 0; slot <= 10; slot++) {
                    if (Ov020_GetSlot(player, slot)->faceUp != 0 &&
                            func_0202a474(Ov020_GetSlot(player, slot)->card.id)) {
                        Ov020_QueueAddSlotEffect(player, slot, 0x161a, 2, effect->copy);
                    }
                }
            }
        }
        data_ov020_0227db50.reply.unk300_16 = 0;
        data_ov020_0227db50.reply.unk300_18 = 0;
        gOv020_Chain.startState = 0;
        gOv020_Chain.choiceState = 0;
        gOv020_Chain.buildState++;
        return 1;
    case 2:
        gOv020_Chain.effect = effect;
        if (effect->startOK || !Ov020_HasStartEffectHandler(effect)) {
            effect->startOK = 1;
            gOv020_Chain.buildState += 2;
            return 1;
        }
        if (Ov020_IsRemoteEffect(effect)) {
            Ov020Effect payload[2];
            int size = sizeof(Ov020Effect);

            Ov020_CopyDuelBytes(&payload[0], effect, size);
            if (previous != 0) {
                Ov020_CopyDuelBytes(&payload[1], previous, size);
                size += sizeof(Ov020Effect);
            }
            Ov020_SendLinkMessage(0x1b, -1, payload, size);
        }
        gOv020_Chain.buildState++;
        gOv020_Chain.handlerState = 0;
    case 3:
        if (!Ov020_IsRemoteEffect(effect)) {
            int result = func_ov020_022295e8(effect, previous);

            if (result != 0) {
                effect->startOK = (u16)(result > 0 ? 1 : 0);
                data_ov020_0227db50.reply.unk300_18 = 1;
            }
        }
        if (data_ov020_0227db50.reply.unk300_18) {
            if (effect->startOK) {
                gOv020_Chain.buildState++;
            } else {
                gOv020_Chain.buildState = 6;
            }
        }
        return 1;
    case 4:
        gOv020_Chain.effect = effect;
        if (effect->choiceOK || !Ov020_HasChooseEffectHandler(effect)) {
            effect->choiceOK = 1;
            gOv020_Chain.buildState += 2;
            return 1;
        }
        if (Ov020_IsRemoteEffect(effect)) {
            Ov020Effect payload[2];
            int size = sizeof(Ov020Effect);

            Ov020_CopyDuelBytes(&payload[0], effect, size);
            if (previous != 0) {
                Ov020_CopyDuelBytes(&payload[1], previous, size);
                size += sizeof(Ov020Effect);
            }
            Ov020_SendLinkMessage(0x19, -1, payload, size);
        }
        gOv020_Chain.buildState++;
        gOv020_Chain.handlerState = 0;
    case 5:
        if (!Ov020_IsRemoteEffect(effect)) {
            int result = func_ov020_0222955c(effect, previous);

            if (result != 0) {
                effect->choiceOK = (u16)(result > 0 ? 1 : 0);
                data_ov020_0227db50.reply.unk300_16 = 1;
            }
        }
        if (data_ov020_0227db50.reply.unk300_16) {
            if (effect->choiceOK) {
                gOv020_Chain.buildState++;
            } else {
                gOv020_Chain.buildState = 6;
            }
        }
        return 1;
    case 6:
        if (effect->startOK && effect->choiceOK) {
            if (data_ov020_0227fc6c.linked != 0) {
                Ov020_SendLinkMessage(0x12, gOv020_Chain.unk494, effect, sizeof(Ov020Effect));
            }
            if (effect->category == 0) {
                int i;
                int player;
                int slot;

                if (Card_GetType(effect->id) == 0x17) {
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0227fc6c.turnPlayer ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (Ov020_IsCardActiveAt(player, slot, 0x184f)) {
                                func_ov020_021dbb4c(player, 0x184f, slot);
                                Ov020_QueueLoseLifePointsByEffect(effect->player, 1000, effect->player != player, 0x184f);
                            }
                        }
                    }
                } else if (Card_GetType(effect->id) == 0x16) {
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0227fc6c.turnPlayer ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (Ov020_IsCardActiveAt(player, slot, 0x15fe)) {
                                func_ov020_021dbb4c(player, 0x15fe, slot);
                                Ov020_QueueGainLifePoints(player, 500);
                            }
                        }
                    }
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0227fc6c.turnPlayer ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (Ov020_IsCardActiveAt(player, slot, 0x171d)) {
                                func_ov020_021dbb4c(player, 0x171d, slot);
                                Ov020_QueueLoseLifePointsByEffect(effect->player, 1000, effect->player != player, 0x171d);
                            }
                        }
                    }
                }
            }
            func_ov020_021b8afc(effect);
            gOv020_Chain.unk494++;
            gOv020_Chain.unk590++;
        } else {
            int i;

            if (effect->slot <= 10 &&
                    ((Ov020_GetSlot(effect->player, effect->slot)->flags >> 1) & 1)) {
                Ov020_QueueCommand((effect->player ? 0x8000 : 0) | 0x38, effect->slot, 0, 0);
            }
            data_ov020_0227e294.count--;
            if (data_ov020_0227e294.count == 0) {
                if (gOv020_Chain.eventCount != 0) {
                    gOv020_Chain.awaitingReply = 1;
                    gOv020_Chain.hasReply = 0;
                }
                gOv020_Chain.building = 0;
                gOv020_Chain.resolving = 0;
                gOv020_Chain.suppressEvents = 0;
                return 1;
            }
            for (i = gOv020_Chain.unk494; i < data_ov020_0227e294.count; i++) {
                Ov020_CopyDuelBytes(&data_ov020_0227e194[i], &data_ov020_0227e194[i + 1],
                        sizeof(Ov020Effect));
            }
        }
        if (gOv020_Chain.unk494 < data_ov020_0227e294.count) {
            gOv020_Chain.buildState = 1;
            return 1;
        }
        gOv020_Chain.buildState++;
    case 7:
        if (func_ov020_02226480()) {
            return 1;
        }
        if (func_ov020_021b8574()) {
            return 1;
        }
        if (data_ov020_0227e294.count < 2) {
            gOv020_Chain.buildState = 11;
            return 1;
        }
        gOv020_Chain.buildState++;
        return 1;
    case 8:
        for (; data_ov020_0227e294.unk82 < data_ov020_0227e294.count; data_ov020_0227e294.unk82++) {
            int slot = data_ov020_0227e196[data_ov020_0227e294.unk82].slot;
            int player = data_ov020_0227e196[data_ov020_0227e294.unk82].player;

            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x11, slot, data_ov020_0227e294.unk82 + 1, 0);
        }
        gOv020_Chain.buildState += 3;
        return 1;
    case 11:
        if (data_ov020_0227e294.count >= 16 || !func_ov020_021dde14(last)) {
            break;
        }
        gOv020_Chain.chainReplyState = 0;
        gOv020_Chain.hasReply = 0;
        gOv020_Chain.buildState++;
    case 12:
        if (func_ov020_021dd840(last, 1 - last->player)) {
            if (gOv020_Chain.hasReply != 0) {
                gOv020_Chain.buildState = 1;
            } else {
                gOv020_Chain.buildState++;
            }
        }
        return 1;
    case 13:
        gOv020_Chain.chainReplyState = 0;
        gOv020_Chain.hasReply = 0;
        gOv020_Chain.buildState++;
    case 14:
        if (func_ov020_021dd840(last, last->player)) {
            if (gOv020_Chain.hasReply != 0) {
                gOv020_Chain.buildState = 1;
            } else {
                gOv020_Chain.buildState++;
            }
        }
        return 1;
    }
    gOv020_Chain.building = 0;
    gOv020_Chain.resolving = 1;
    gOv020_Chain.resolveState = 0;
    data_ov020_0227e294.unk82 = data_ov020_0227e294.count;
    gOv020_Chain.suppressEvents = 0;
    gOv020_Chain.eventCount = 0;
    gOv020_Chain.awaitingReply = 0;
    return 1;
}
