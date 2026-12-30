typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 7;
    u32 unk0_21 : 1;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} CardWord;

typedef struct {
    char pad0[0x14];
    u32 unk14;
    char pad18[0x3fc];
    CardWord unk414[0xee];
} UnkPlayer;

typedef struct {
    u32 unk0;
    char pad4[0x7c8];
} Unk_Player;

typedef struct {
    char pad0[0x9e8];
    u32 unk9e8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02238224(int player) {
    u32 index;
    CardWord *card;
    u32 packed;

    if (data_ov020_0228204c.unk9e8 != 0) {
        return 1;
    }
    index = 0;
    if (data_ov020_02281060[player & 1].unk0 > index) {
        card = data_ov020_0228104c[player & 1].unk414;
        packed = (((u32)player << 31) & 0x80000000) | 0x44e0000;
        do {
            if (card->id == 0x1459 && card->unk0_21 == 0) {
                func_ov020_021e04ec(packed | (card->id & 0xffff),
                                    (u16)(card->unk0_13 + card->unk0_22 * 2), 0);
            }
            index++;
            card++;
        } while (index < data_ov020_0228104c[player & 1].unk14);
    }
    data_ov020_0228204c.unk9e8++;
    return 0;
}
