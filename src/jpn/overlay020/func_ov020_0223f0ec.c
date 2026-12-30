#include "../game/ov020_duel_link.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"

extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

void func_ov020_0223f0ec(void) {
    int i;

    data_ov020_0227d1c0.phase = 0;
    data_ov020_0227d1c0.unk15 = 0;
    data_ov020_0227d1c0.unk16 = 0;
    data_ov020_0227d1c0.unk17 = 0;
    data_ov020_0227d1c0.unk12_4 = 1;
    data_ov020_0227d1c0.unk12_5 = 0;
    for (i = 0; i < data_ov020_0227d1c0.count; i++) {
        u16 first = data_ov020_0227d1c0.unkC[i];
        u16 second = data_ov020_0227d1c0.unkC[i];

        data_ov020_0227d1c0.unk9[i] =
            Ov020_GetSlot((u8)first, (u8)(first >> 8))->card.player +
            Ov020_GetSlot(second & 0xff, ((u16)second >> 8) & 0xff)->card.index * 2;
    }
    if (data_ov020_0227d1c0.faceUp || (data_ov020_0227d1c0.unk4 & 4)) {
        Ov020_QueueSetPlayerFlag(data_ov020_0227d1c0.player, 0x10, 1);
    }
    if (gOv020_PlayerTypes[data_ov020_0227d1c0.player] == 2) {
        data_ov020_0227d1c0.unk12_5 = 1;
        Ov020_SendLinkMessage(0x15, -1, &data_ov020_0227d1c0, sizeof(data_ov020_0227d1c0));
        data_ov020_0227d8b0.reply.unk300_6 = 0;
    }
}
