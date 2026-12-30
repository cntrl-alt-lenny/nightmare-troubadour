#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_02280274 data_ov020_02280274;
extern Ov020EffectChain data_ov020_02280674;
extern Ov020QueuedEffect data_ov020_02280574[];

extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);
extern void func_ov020_021bbe28(void *dst, int size);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);

void func_ov020_021e0530(int queue, u32 trigger, int copy, u32 value) {
    Ov020QueuedEffect *effect;
    u32 id;
    u16 payload[6];
    u16 player, swapPlayer, category, slot, event;

    id = trigger & 0xffff;
    if (id == 0) {
        return;
    }
    if (data_ov020_0228204c.linked != 0
            && data_ov020_0228204c.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
        payload[0] = queue;
        payload[1] = trigger;
        payload[2] = trigger >> 16;
        payload[3] = value;
        payload[4] = value >> 16;
        payload[5] = copy;
        Ov020_SendLinkMessage(0x14, -1, payload, 12);
        return;
    }
    if (queue != 0) {
        effect = &data_ov020_02280574[data_ov020_02280674.count];
    } else {
        effect = &data_ov020_02280274.pending[data_ov020_02280274.pendingCount];
    }
    func_ov020_021bbe28(effect, sizeof(Ov020QueuedEffect));
    effect->id = id;
    player = (trigger & 0x80000000) >> 31;
    effect->player = player;
    swapPlayer = (trigger & 0x1000000) >> 24;
    category = (trigger & 0xe00000) >> 21;
    slot = (trigger & 0x1f0000) >> 16;
    event = (trigger & 0x7e000000) >> 25;
    effect->swapPlayer = swapPlayer;
    effect->category = category;
    effect->slot = slot;
    effect->event = event;
    effect->copyFlags = (effect->copyFlags & 0xffffe01f) | ((copy & 0xff) << 5);
    effect->value = value;
    if (queue != 0) {
        data_ov020_02280674.count++;
    } else {
        data_ov020_02280274.pendingCount++;
    }
    if (effect->slot > 10) {
        return;
    }
    if (effect->category != 0) {
        return;
    }
    func_ov020_021da788(effect->player, effect->slot, 1, 1);
}
