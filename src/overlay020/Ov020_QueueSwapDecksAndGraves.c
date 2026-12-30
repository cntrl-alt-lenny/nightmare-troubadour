typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x10];
    u32 deckCount;
    u32 graveCount;
    u8 pad18[0x280];
    UnkCard unk298[0x5f];
    UnkCard unk414[0xee];
} UnkPlayer;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];
extern int Card_GetFrame(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueDeckShuffle(int player);

void Ov020_QueueSwapDecksAndGraves(void) {
    int i;
    int j;
    int player;
    u32 n;

    for (i = 0; i < 2; i++) {
        player = (data_ov020_0228204c.unk9b0 ^ i) & 1;

        for (n = 0; n < data_ov020_0228104c[player].graveCount; n++) {
            if (Card_GetFrame(data_ov020_0228104c[player].unk414[n].id) == 2) {
                Ov020_QueueCommand(0x3e,
                        player | 0x1c |
                                (u8)(data_ov020_0228104c[player].unk414[n].unk0_13 +
                                        data_ov020_0228104c[player].unk414[n].unk0_22 * 2) << 6,
                        player | 0x58, 0);
            }
        }
    }
    for (j = 0; j < 2; j++) {
        player = data_ov020_0228204c.unk9b0 ^ j;

        for (n = 0; n < data_ov020_0228104c[player & 1].deckCount; n++) {
            if (data_ov020_0228104c[player & 1].unk298[n].id == 0x12a1 &&
                    Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                            data_ov020_0228104c[player & 1].unk298[n].unk0_13 +
                                    data_ov020_0228104c[player & 1].unk298[n].unk0_22 * 2)) {
                Ov020_QueueCommand(0x3e,
                        (player & 1) | 0x1a |
                                (u8)(data_ov020_0228104c[player & 1].unk298[n].unk0_13 +
                                        data_ov020_0228104c[player & 1].unk298[n].unk0_22 * 2) << 6,
                        ((1 - player) & 1) | 0x5a, 0);
            }
        }
    }
    Ov020_QueueCommand(0x59, 0, 0, 0);
    Ov020_QueueDeckShuffle(data_ov020_0228204c.unk9b0);
    Ov020_QueueDeckShuffle(1 - data_ov020_0228204c.unk9b0);
}
