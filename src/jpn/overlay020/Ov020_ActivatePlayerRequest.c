#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

typedef struct {
    u16 unk0;
    u8 unk2[0x10];
} UnkMessage;

extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

void Ov020_ActivatePlayerRequest(void) {
    UnkMessage message;

    data_ov020_0227f9cc.requestActive = 1;
    data_ov020_0227f9cc.requestState = 0;
    data_ov020_0227f9cc.requestRemote = 0;
    if (data_ov020_0227f9cc.requestPlayer != (gOv020_DuelInfo.localPlayer ^ 1)) {
        return;
    }
    if (data_ov020_0227f9cc.linked == 0) {
        return;
    }
    message.unk0 = data_ov020_0227f9cc.requestKind;
    Ov020_CopyDuelBytes(message.unk2, gOv020_RequestValues, sizeof(message.unk2));
    Ov020_SendLinkMessage(0x1d, -1, &message, sizeof(message));
    data_ov020_0227d8b0.reply.unk300 &= ~0x4000;
    data_ov020_0227f9cc.requestRemote = 1;
}
