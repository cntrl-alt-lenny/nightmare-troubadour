typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xa58];
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
    u16 unk6E;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer gOv020_Duel[];
extern UnkCount gOv020_HandCounts[];
extern Unk_02282a4c data_ov020_02282a4c;
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern void Ov020_QueueRemoveFromPlayByHandCopy(int player, UnkCard *card, int flags);

int func_ov020_0223a900(int player, int flag, int count) {
    int index;
    UnkCard *card;
    int indexOnly = count == 0;

    if (gOv020_HandCounts[player & 1].unk0 == 0) {
        return 1;
    }
    switch (data_ov020_0228204c.unka58) {
    case 0:
        data_ov020_02282a4c.unk6E = count + indexOnly;
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        if (data_ov020_02282a4c.unk6E != 0) {
            index = Ov020_Random(gOv020_HandCounts[player & 1].unk0);
            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x51, 0, 0, 0);
            card = &gOv020_Duel[player & 1].unk158[index];
            Ov020_QueueShowTargetCopy(player, 11, card->index * 2 + card->player);
            if (indexOnly) {
                data_ov020_02282a4c.unk6C = index;
                data_ov020_0228204c.unka58++;
                return 0;
            }
            Ov020_QueueRemoveFromPlayByHandCopy(player, card, flag != 0);
            data_ov020_02282a4c.unk6E--;
            return 0;
        }
        data_ov020_0228204c.unka58++;
        return 0;
    }
    return 1;
}
