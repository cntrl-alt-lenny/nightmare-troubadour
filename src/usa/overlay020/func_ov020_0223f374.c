#include "../game/ov020_duel_link.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"

extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

void func_ov020_0223f374(void) {
    int i;

    data_ov020_0227d460.phase = 0;
    data_ov020_0227d460.unk15 = 0;
    data_ov020_0227d460.unk16 = 0;
    data_ov020_0227d460.unk17 = 0;
    data_ov020_0227d460.unk12_4 = 1;
    data_ov020_0227d460.unk12_5 = 0;
    for (i = 0; i < data_ov020_0227d460.count; i++) {
        u16 first = data_ov020_0227d460.unkC[i];
        u16 second = data_ov020_0227d460.unkC[i];

        data_ov020_0227d460.unk9[i] =
            Ov020_GetSlot((u8)first, (u8)(first >> 8))->card.player +
            Ov020_GetSlot(second & 0xff, ((u16)second >> 8) & 0xff)->card.index * 2;
    }
    if (data_ov020_0227d460.faceUp || (data_ov020_0227d460.unk4 & 4)) {
        Ov020_QueueSetPlayerFlag(data_ov020_0227d460.player, 0x10, 1);
    }
    if (gOv020_PlayerTypes[data_ov020_0227d460.player] == 2) {
        data_ov020_0227d460.unk12_5 = 1;
        Ov020_SendLinkMessage(0x15, -1, &data_ov020_0227d460, sizeof(data_ov020_0227d460));
        data_ov020_0227db50.reply.unk300_6 = 0;
    }
}
