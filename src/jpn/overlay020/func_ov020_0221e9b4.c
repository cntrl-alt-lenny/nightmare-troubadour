#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void func_ov020_0221e9b4(int askForReply) {
    u16 packet[98];
    u32 i;
    u32 words;

    if (data_ov020_0227f9cc.linked == 0) {
        return;
    }
    words = 0;
    packet[words++] = gOv020_Chain.eventCount;
    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        u32 value;

        packet[words++] = gOv020_Chain.events[i];
        value = gOv020_Chain.details[i];
        packet[words++] = value;
        packet[words++] = value >> 16;
    }
    Ov020_SendLinkMessage((u16)(askForReply ? 12 : 11), -1, packet, words * 2);
}
