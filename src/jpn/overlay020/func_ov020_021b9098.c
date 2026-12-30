#include "../game/ov020_request.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern u16 data_ov020_0227d8b2[];
extern u16 data_ov020_0227d8b4[];
extern Ov020Effect data_ov020_0227def4[];
extern u16 data_ov020_02280438[];

extern int func_ov020_02254a20(void *message);
extern int func_ov020_022549fc(void);
extern int func_ov020_021b9088(void);
extern int Ov020_ShowResultPrompt(void);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_0223f0b4(void);
extern void func_ov020_0221ea74(int event, u32 details);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021d86fc(void);
extern void Ov020_EndEventGroup(void);
extern void func_ov020_02229cb0(int player, int slot, int index, int action);
extern void func_ov020_021b89b8(Ov020Effect *effect);
extern void func_ov020_021de29c(int queue, u32 trigger, int copy, u32 value);
extern void func_ov020_021d1658(u16 command, u16 a, u16 b, u16 c);

typedef struct {
    u16 player;
    u16 slot;
    u16 index;
} TargetPayload;

int func_ov020_021b9098(void) {
    int size;
    int i;
    u16 *payload;
    int count;
    Ov020Effect *effect;
    const TargetPayload *target;

    if (data_ov020_0227d8b0.reply.unk300_5) {
        return 1;
    }
    data_ov020_0227d8b0.message = 0;
    size = func_ov020_02254a20(&data_ov020_0227d8b0);
    if (size == 0) {
        if (func_ov020_022549fc() == 0 || func_ov020_021b9088() != 0) {
            data_ov020_0227f9cc.unk9cc = 1;
            return 0;
        }
        return 1;
    }
    Ov020_AdjustLinkMessageBalance(data_ov020_0227d8b0.message, 0);
    switch (data_ov020_0227d8b0.message) {
    case 0:
        return 1;
    case 2:
        data_ov020_0227d8b0.reply.unk300_5 = 1;
        gOv020_DuelInfo.winner = data_ov020_0227f9cc.winner =
            data_ov020_0227d8b0.args[0] < 3 ? 3 - data_ov020_0227d8b0.args[0] : 3;
        Ov020_SendShortLinkMessage(3, 0, 0, 0);
        if (gOv020_PlayerTypes[gOv020_DuelInfo.localPlayer] != 1) {
            Ov020_ShowResultPrompt();
        }
        return 1;
    case 3:
        data_ov020_0227d8b0.reply.unk300_5 = 1;
        return 1;
    case 21:
        Ov020_CopyDuelBytes(&data_ov020_0227d1c0, data_ov020_0227d8b2, sizeof(Ov020Summon));
        func_ov020_0223f0b4();
        return 1;
    case 22:
        data_ov020_0227d8b0.reply.unk300_6 = 1;
        return 1;
    case 9:
        func_ov020_0221ea74(data_ov020_0227d8b0.args[0],
                data_ov020_0227d8b0.args[1] | ((u32)data_ov020_0227d8b0.args[2] << 16));
        return 1;
    case 10:
        switch (data_ov020_0227d8b0.args[0]) {
        case 1:
            Ov020_BeginEventGroup();
            break;
        case 2:
            func_ov020_021d86fc();
            break;
        case 0:
            Ov020_EndEventGroup();
            break;
        }
        return 1;
    case 12:
        gOv020_Chain.unk590 = 0;
        gOv020_Chain.linkReplyState = 0;
        gOv020_Chain.replyingToChain = 0;
        data_ov020_0227d8b0.reply.unk300_9 = 1;
    case 11:
        payload = data_ov020_0227d8b2;
        count = data_ov020_0227d8b0.args[0];
        payload++;
        gOv020_Chain.eventCount = count;
        for (i = 0; i < count; i++) {
            gOv020_Chain.events[i] = payload[0];
            gOv020_Chain.details[i] = payload[1] | ((u32)payload[2] << 16);
            payload += 3;
        }
        return 1;
    case 13:
        data_ov020_0227d8b0.reply.unk300_10 = 1;
        return 1;
    case 14:
        data_ov020_0227f9cc.selectionPlayer = gOv020_DuelInfo.localPlayer ^ 1;
        target = (const TargetPayload *)data_ov020_0227d8b2;
        func_ov020_02229cb0(target->player, target->slot, target->index, 3);
        gOv020_Chain.hasReply = 1;
        data_ov020_0227d8b0.reply.unk300_10 = 1;
        return 1;
    case 18:
        effect = &data_ov020_0227def4[data_ov020_0227d8b0.args[0]];
        Ov020_CopyDuelBytes(effect, data_ov020_0227d8b4, sizeof(Ov020Effect));
        func_ov020_021b89b8(effect);
        return 1;
    case 19:
        gOv020_Chain.unk590 = data_ov020_0227d8b0.args[0];
        return 1;
    case 20:
        func_ov020_021de29c(data_ov020_0227d8b0.args[0],
                data_ov020_0227d8b0.args[1] | ((u32)data_ov020_0227d8b0.args[2] << 16),
                data_ov020_0227d8b0.args[5],
                data_ov020_0227d8b0.args[3] | ((u32)data_ov020_0227d8b0.args[4] << 16));
        return 1;
    case 15:
        gOv020_Chain.unk590 = data_ov020_0227d8b0.args[0];
        gOv020_Chain.replyingToChain = 1;
        gOv020_Chain.linkReplyState = 0;
        data_ov020_0227d8b0.reply.unk300_9 = 1;
        return 1;
    case 16:
        data_ov020_0227d8b0.reply.unk300_10 = 1;
        return 1;
    case 17:
        data_ov020_0227f9cc.selectionPlayer = gOv020_DuelInfo.localPlayer ^ 1;
        target = (const TargetPayload *)data_ov020_0227d8b2;
        func_ov020_02229cb0(target->player, target->slot, target->index, 3);
        gOv020_Chain.hasReply = 1;
        data_ov020_0227d8b0.reply.unk300_10 = 1;
        return 1;
    case 29:
        Ov020_StartPlayerRequestWithValues(gOv020_DuelInfo.localPlayer, data_ov020_0227d8b0.args[0],
                data_ov020_0227d8b4, 8);
        data_ov020_0227f9cc.requestRemote = 1;
        return 1;
    case 30:
        Ov020_CopyDuelBytes(data_ov020_02280438, data_ov020_0227d8b2, 0x10);
        data_ov020_0227d8b0.reply.unk300_14 = 1;
        return 1;
    case 27:
        data_ov020_0227dbb0.effects[1].id = 0;
        Ov020_CopyDuelBytes(data_ov020_0227dbb4, data_ov020_0227d8b2, size);
        data_ov020_0227d8b0.reply.unk33d = 0;
        data_ov020_0227d8b0.reply.unk300_17 = 1;
        return 1;
    case 28:
        data_ov020_0227d8b0.reply.unk300_18 = 1;
        Ov020_CopyDuelBytes(&data_ov020_0227def4[gOv020_Chain.unk494],
                data_ov020_0227d8b2, sizeof(Ov020Effect));
        return 1;
    case 25:
        data_ov020_0227dbb0.effects[1].id = 0;
        Ov020_CopyDuelBytes(data_ov020_0227dbb4, data_ov020_0227d8b2, size);
        data_ov020_0227d8b0.reply.unk33e = 0;
        data_ov020_0227d8b0.reply.unk300_15 = 1;
        return 1;
    case 26:
        data_ov020_0227d8b0.reply.unk300_16 = 1;
        Ov020_CopyDuelBytes(&data_ov020_0227def4[gOv020_Chain.unk494],
                data_ov020_0227d8b2, sizeof(Ov020Effect));
        return 1;
    case 23:
        data_ov020_0227dbb0.unk42 = data_ov020_0227d8b0.args[0];
        data_ov020_0227dbb0.unk40 = data_ov020_0227dbb0.unk42 > 1 ? 1 : 0;
        Ov020_CopyDuelBytes(data_ov020_0227dbb4, data_ov020_0227d8b4, 2 * sizeof(Ov020Effect));
        data_ov020_0227d8b0.reply.unk33f = 0;
        data_ov020_0227d8b0.reply.unk300_19 = 1;
        return 1;
    case 24:
        payload = data_ov020_0227d8b2;
        gOv020_Chain.resolveResult = 0;
        Ov020_CopyDuelBytes(&data_ov020_0227def4[data_ov020_0227dff4.count - 1], payload,
                sizeof(Ov020Effect));
        if (data_ov020_0227dff4.count > 1) {
            Ov020_CopyDuelBytes(&data_ov020_0227def4[data_ov020_0227dff4.count - 2], payload + 12,
                    sizeof(Ov020Effect));
        }
        return 1;
    case 4:
        data_ov020_0227d8b0.reply.unk300_3 = 1;
        return 1;
    case 5:
        gOv020_DuelInfo.randomSeed = ((u32)data_ov020_0227d8b0.args[1] << 16) + data_ov020_0227d8b0.args[0];
        data_ov020_0227d8b0.reply.unk300_4 = 1;
        return 1;
    case 6:
        return 1;
    case 7:
        func_ov020_021d1658(data_ov020_0227d8b0.args[0], data_ov020_0227d8b0.args[1],
                data_ov020_0227d8b0.args[2], data_ov020_0227d8b0.args[3]);
        return 1;
    case 8:
        data_ov020_0227d8b0.reply.unk300_8 = 1;
        return 1;
    case 1:
        data_ov020_0227f9cc.unk9cc = 1;
        return 0;
    default:
        Ov020_SendShortLinkMessage(1, 0, 0, 0);
        data_ov020_0227f9cc.unk9cc = 1;
        return 0;
    }
}
