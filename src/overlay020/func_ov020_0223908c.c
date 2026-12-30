#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"

typedef struct {
    u16 unk0;
    u8 unk2[0x10];
} UnkMessage;

extern Ov020DuelView data_ov020_0228204c;
extern u8 data_ov020_02282aa8[];
extern Ov020_0227ff30 data_ov020_0227ff30;
extern void Ov020_CopyDuelBytes(void *destination, const void *source, int size);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void func_ov020_0223908c(void) {
    UnkMessage message;

    data_ov020_0228204c.unka4c = 1;
    data_ov020_0228204c.unka58 = 0;
    data_ov020_0228204c.unka48 = 0;
    if (data_ov020_0228204c.unka50 != (gOv020_DuelInfo.localPlayer ^ 1)) {
        return;
    }
    if (data_ov020_0228204c.linked == 0) {
        return;
    }
    message.unk0 = data_ov020_0228204c.unka54;
    Ov020_CopyDuelBytes(message.unk2, data_ov020_02282aa8, sizeof(message.unk2));
    Ov020_SendLinkMessage(0x1d, -1, &message, sizeof(message));
    data_ov020_0227ff30.unk300 &= ~0x4000;
    data_ov020_0228204c.unka48 = 1;
}
