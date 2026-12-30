#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0x158];
    Ov020_021d5140 unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern Ov020DuelView data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern Ov020_02282a4c data_ov020_02282a4c;
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021d45b4(int player, int area, int value);
extern void func_ov020_021d5140(int player, Ov020_021d5140 *card, int flags);

int func_ov020_0223a900(int player, int flag, int count) {
    int index;
    Ov020_021d5140 *card;
    int indexOnly = count == 0;

    if (data_ov020_02281058[player & 1].unk0 == 0) {
        return 1;
    }
    switch (data_ov020_0228204c.unka58) {
    case 0:
        data_ov020_02282a4c.unk6E = count + indexOnly;
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        if (data_ov020_02282a4c.unk6E != 0) {
            index = Ov020_Random(data_ov020_02281058[player & 1].unk0);
            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x51, 0, 0, 0);
            card = &data_ov020_0228104c[player & 1].unk158[index];
            func_ov020_021d45b4(player, 11, card->index * 2 + card->player);
            if (indexOnly) {
                data_ov020_02282a4c.unk6c = index;
                data_ov020_0228204c.unka58++;
                return 0;
            }
            func_ov020_021d5140(player, card, flag != 0);
            data_ov020_02282a4c.unk6E--;
            return 0;
        }
        data_ov020_0228204c.unka58++;
        return 0;
    }
    return 1;
}
