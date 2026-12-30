typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
} Ov020Effect;

typedef struct UnkCard UnkCard;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    int count;
    char pad4[0x7c8];
} UnkCount;

typedef struct {
    char pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern UnkState gOv020_Chain;
extern UnkCount gOv020_HandCounts[];
extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern UnkCard *Ov020_GetListCardByOrder(int index);
extern int Ov020_ReturnGraveCardToHandOrExtra(Ov020Effect *effect, int player, UnkCard *card);

int Ov020_ResolveBeckoningLight(Ov020Effect *effect) {
    int count;

    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        gOv020_Chain.unk4a4 = gOv020_HandCounts[effect->player & 1].count;
        return 0x7f;
    case 0x7f:
        if (gOv020_HandCounts[effect->player & 1].count == 0) {
            return 0x7e;
        }
        Ov020_DiscardHandCard(effect->player, 0, 0);
        return 0x7f;
    case 0x7e:
        count = gOv020_Chain.unk4a4;
        if (count >= 0x20) {
            count = 0x20;
        }
        Ov020_OpenCardList(effect->player, count + 6, effect->id, 0);
        gOv020_Chain.unk4a4 = 0;
        return 0x7d;
    case 0x7d:
        if (gOv020_Chain.unk4a4 < data_ov020_0228204c.unkA04) {
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player,
                                Ov020_GetListCardByOrder(gOv020_Chain.unk4a4 + 1));
            gOv020_Chain.unk4a4++;
            return 0x7d;
        }
        return 0;
    }
    return 0;
}
