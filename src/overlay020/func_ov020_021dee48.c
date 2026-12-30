#include "game/ov020_chain.h"
#include "game/ov020_slot_stats.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 16;
    u32 unk300_16 : 1;
    u32 unk300_17 : 1;
    u32 unk300_18 : 1;
    u32 unk300_19 : 13;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
    u16 unk82;
} Unk_02280674;

typedef struct {
    u16 player : 1;
    u16 slot : 5;
    u16 unk0_6 : 10;
    u8 pad2[0x16];
} UnkLinkLocation;

extern Unk_02280674 data_ov020_02280674;
extern Ov020Effect data_ov020_02280574[];
extern Unk_0227ff30 data_ov020_0227ff30;
extern UnkLinkLocation data_ov020_02280576[];

extern int func_ov020_021ba614(void);
extern int func_ov020_0222ab60(void);
extern void func_ov020_02220d9c(int kind);
extern int func_ov020_021dff78(Ov020Effect *effect);
extern void func_ov020_021ddbbc(int player, int area, u16 cardId, int index);
extern u32 Card_GetType(int id);
extern int func_0202a61c(int id);
extern int Ov020_IsRemoteEffect(Ov020Effect *effect);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);
extern int func_ov020_0222b748(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_0222b6bc(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);
extern void Ov020_QueueGainLifePoints(int side, int amount);
extern void func_ov020_021bab9c(Ov020Effect *effect);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_022285e0(void);
extern int func_ov020_021dfee0(Ov020Effect *effect);
extern int func_ov020_021df8fc(Ov020Effect *effect, int player);

int func_ov020_021dee48(void) {
    Ov020Effect *effect = &data_ov020_02280574[gOv020_Chain.unk494];
    Ov020Effect *previous = gOv020_Chain.unk494 > 0
            ? &data_ov020_02280574[gOv020_Chain.unk494 - 1] : 0;
    Ov020Effect *last = &data_ov020_02280574[data_ov020_02280674.unk80 - 1];

    switch (gOv020_Chain.buildState) {
    case 0:
        if (func_ov020_021ba614()) {
            return 1;
        }
        if (func_ov020_0222ab60()) {
            return 1;
        }
        gOv020_Chain.unk494 = 0;
        gOv020_Chain.suppressEvents = 1;
        data_ov020_02280674.unk82 = 0;
        gOv020_Chain.unk590 = 0;
        func_ov020_02220d9c(0);
        gOv020_Chain.buildState++;
        return 1;
    case 1:
        if (func_ov020_021dff78(effect)) {
            func_ov020_021ddbbc(effect->player, effect->slot, effect->id, effect->copy);
        }
        if (Card_GetType(effect->id) == 0x16 && effect->category == 0) {
            int player;
            int slot;

            for (player = 0; player < 2; player++) {
                for (slot = 0; slot <= 10; slot++) {
                    if (Ov020_GetSlot(player, slot)->faceUp != 0 &&
                            func_0202a61c(Ov020_GetSlot(player, slot)->card.id)) {
                        Ov020_QueueAddSlotEffect(player, slot, 0x161a, 2, effect->copy);
                    }
                }
            }
        }
        data_ov020_0227ff30.unk300_16 = 0;
        data_ov020_0227ff30.unk300_18 = 0;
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
            int result = func_ov020_0222b748(effect, previous);

            if (result != 0) {
                effect->startOK = (u16)(result > 0 ? 1 : 0);
                data_ov020_0227ff30.unk300_18 = 1;
            }
        }
        if (data_ov020_0227ff30.unk300_18) {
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
            int result = func_ov020_0222b6bc(effect, previous);

            if (result != 0) {
                effect->choiceOK = (u16)(result > 0 ? 1 : 0);
                data_ov020_0227ff30.unk300_16 = 1;
            }
        }
        if (data_ov020_0227ff30.unk300_16) {
            if (effect->choiceOK) {
                gOv020_Chain.buildState++;
            } else {
                gOv020_Chain.buildState = 6;
            }
        }
        return 1;
    case 6:
        if (effect->startOK && effect->choiceOK) {
            if (data_ov020_0228204c.linked != 0) {
                Ov020_SendLinkMessage(0x12, gOv020_Chain.unk494, effect, sizeof(Ov020Effect));
            }
            if (effect->category == 0) {
                int i;
                int player;
                int slot;

                if (Card_GetType(effect->id) == 0x17) {
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0228204c.turnPlayer ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (Ov020_IsCardActiveAt(player, slot, 0x184f)) {
                                func_ov020_021ddc08(player, 0x184f, slot);
                                Ov020_QueueLoseLifePointsByEffect(effect->player, 1000, effect->player != player, 0x184f);
                            }
                        }
                    }
                } else if (Card_GetType(effect->id) == 0x16) {
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0228204c.turnPlayer ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (Ov020_IsCardActiveAt(player, slot, 0x15fe)) {
                                func_ov020_021ddc08(player, 0x15fe, slot);
                                Ov020_QueueGainLifePoints(player, 500);
                            }
                        }
                    }
                    for (i = 0; i < 2; i++) {
                        player = data_ov020_0228204c.turnPlayer ^ i;
                        for (slot = 0; slot <= 10; slot++) {
                            if (Ov020_IsCardActiveAt(player, slot, 0x171d)) {
                                func_ov020_021ddc08(player, 0x171d, slot);
                                Ov020_QueueLoseLifePointsByEffect(effect->player, 1000, effect->player != player, 0x171d);
                            }
                        }
                    }
                }
            }
            func_ov020_021bab9c(effect);
            gOv020_Chain.unk494++;
            gOv020_Chain.unk590++;
        } else {
            int i;

            if (effect->slot <= 10 &&
                    ((Ov020_GetSlot(effect->player, effect->slot)->flags >> 1) & 1)) {
                Ov020_QueueCommand((effect->player ? 0x8000 : 0) | 0x38, effect->slot, 0, 0);
            }
            data_ov020_02280674.unk80--;
            if (data_ov020_02280674.unk80 == 0) {
                if (gOv020_Chain.eventCount != 0) {
                    gOv020_Chain.awaitingReply = 1;
                    gOv020_Chain.hasReply = 0;
                }
                gOv020_Chain.building = 0;
                gOv020_Chain.resolving = 0;
                gOv020_Chain.suppressEvents = 0;
                return 1;
            }
            for (i = gOv020_Chain.unk494; i < data_ov020_02280674.unk80; i++) {
                Ov020_CopyDuelBytes(&data_ov020_02280574[i], &data_ov020_02280574[i + 1],
                        sizeof(Ov020Effect));
            }
        }
        if (gOv020_Chain.unk494 < data_ov020_02280674.unk80) {
            gOv020_Chain.buildState = 1;
            return 1;
        }
        gOv020_Chain.buildState++;
    case 7:
        if (func_ov020_022285e0()) {
            return 1;
        }
        if (func_ov020_021ba614()) {
            return 1;
        }
        if (data_ov020_02280674.unk80 < 2) {
            gOv020_Chain.buildState = 11;
            return 1;
        }
        gOv020_Chain.buildState++;
        return 1;
    case 8:
        for (; data_ov020_02280674.unk82 < data_ov020_02280674.unk80; data_ov020_02280674.unk82++) {
            int slot = data_ov020_02280576[data_ov020_02280674.unk82].slot;
            int player = data_ov020_02280576[data_ov020_02280674.unk82].player;

            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x11, slot, data_ov020_02280674.unk82 + 1, 0);
        }
        gOv020_Chain.buildState += 3;
        return 1;
    case 11:
        if (data_ov020_02280674.unk80 >= 16 || !func_ov020_021dfee0(last)) {
            break;
        }
        gOv020_Chain.chainReplyState = 0;
        gOv020_Chain.hasReply = 0;
        gOv020_Chain.buildState++;
    case 12:
        if (func_ov020_021df8fc(last, 1 - last->player)) {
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
        if (func_ov020_021df8fc(last, last->player)) {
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
    data_ov020_02280674.unk82 = data_ov020_02280674.unk80;
    gOv020_Chain.suppressEvents = 0;
    gOv020_Chain.eventCount = 0;
    gOv020_Chain.awaitingReply = 0;
    return 1;
}
