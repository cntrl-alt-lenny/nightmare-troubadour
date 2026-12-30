#include "game/ov020_duel_info.h"
#include "game/ov020_request_values.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x300];
    u32 unk300;
} Unk_0227ff30;

typedef struct {
    u16 unk0;
    u8 unk2[0x10];
} UnkMessage;

extern Unk_0227ff30 data_ov020_0227ff30;
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov020_ActivatePlayerRequest(void) {
    UnkMessage message;

    data_ov020_0228204c.requestActive = 1;
    data_ov020_0228204c.requestState = 0;
    data_ov020_0228204c.requestRemote = 0;
    if (data_ov020_0228204c.requestPlayer != (gOv020_DuelInfo.localPlayer ^ 1)) {
        return;
    }
    if (data_ov020_0228204c.linked == 0) {
        return;
    }
    message.unk0 = data_ov020_0228204c.requestKind;
    Ov020_CopyDuelBytes(message.unk2, gOv020_RequestValues, sizeof(message.unk2));
    Ov020_SendLinkMessage(0x1d, -1, &message, sizeof(message));
    data_ov020_0227ff30.unk300 &= ~0x4000;
    data_ov020_0228204c.requestRemote = 1;
}
