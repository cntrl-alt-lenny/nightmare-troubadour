#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern Ov020Summon data_ov020_0227f840;
extern int gOv020_PlayerTypes[];
extern Ov020_0227ff30 data_ov020_0227ff30;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void func_ov020_022414d4(void) {
    int i;

    data_ov020_0227f840.phase = 0;
    data_ov020_0227f840.unk15 = 0;
    data_ov020_0227f840.unk16 = 0;
    data_ov020_0227f840.unk17 = 0;
    data_ov020_0227f840.unk12_4 = 1;
    data_ov020_0227f840.unk12_5 = 0;
    for (i = 0; i < data_ov020_0227f840.count; i++) {
        u16 first = data_ov020_0227f840.unkC[i];
        u16 second = data_ov020_0227f840.unkC[i];

        data_ov020_0227f840.unk9[i] =
            func_ov020_021ca8b8((u8)first, (u8)(first >> 8))->copyLow +
            func_ov020_021ca8b8(second & 0xff, ((u16)second >> 8) & 0xff)->copyHigh * 2;
    }
    if (data_ov020_0227f840.faceUp || (data_ov020_0227f840.unk4 & 4)) {
        Ov020_QueueSetPlayerFlag(data_ov020_0227f840.player, 0x10, 1);
    }
    if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 2) {
        data_ov020_0227f840.unk12_5 = 1;
        Ov020_SendLinkMessage(0x15, -1, &data_ov020_0227f840, sizeof(data_ov020_0227f840));
        data_ov020_0227ff30.unk300_6 = 0;
    }
}
