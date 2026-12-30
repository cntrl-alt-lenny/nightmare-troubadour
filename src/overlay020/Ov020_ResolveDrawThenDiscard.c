typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u8 pad4[4];
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkc;
    u8 pad10[0x148];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_QueueEffectDraw(int player, int count);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveDrawThenDiscard(Ov020Effect *effect) {
    int side;
    int drawCount = 0;

    switch (effect->id) {
    case 0x12cc:
        drawCount = 3;
        side = effect->targets[0] & 1;
        break;
    case 0x187d:
        drawCount = 2;
        side = effect->player;
        break;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        data_ov020_02280274.unk4a4 = data_ov020_02281058[side & 1].unk0;
        Ov020_QueueEffectDraw(side, drawCount);
        return 0x7f;
    case 0x7f: {
        u32 count = data_ov020_02281058[side & 1].unk0;
        u32 i;
        int hits = 0;
        int delta = count - data_ov020_02280274.unk4a4;
        int amount;

        i = 0;
        if (i < count) {
            UnkCard *card;
            UnkPlayer *player = &data_ov020_0228104c[side & 1];

            card = player->unk158;
            do {
                if (Ov020_SlotHasEffectValue(side, 11, 0x12a1, card->player + card->index * 2) != 0) {
                    hits++;
                }
                i++;
                card++;
            } while (i < player->unkc);
        }
        amount = delta - 1;
        if (hits > 1) {
            amount -= hits - 1;
        }
        if (amount > 0) {
            Ov020_RequestDiscard(side, amount, 0, 0);
        }
        return 0x7e;
    }
    }
    return 0;
}
