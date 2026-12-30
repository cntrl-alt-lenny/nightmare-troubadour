typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 7;
    u32 unk0_21 : 1;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    char pad4[0x7c8];
} UnkCount;

typedef struct {
    int lifePoints;
    char pad4[0x10];
    u32 unk14;
    char pad18[0x3fc];
    Ov020CardWord unk414[0xee];
} UnkPlayer;

extern UnkCount data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02237bac(int player) {
    u32 i;
    Ov020CardWord *card;
    u32 packed;
    UnkPlayer *row;

    if (Ov020_SlotHasEffect(player, 0xb, 0x1181) == 0) {
        i = 0;
        if (data_ov020_02281060[player & 1].unk0 > i) {
            row = &data_ov020_0228104c[player & 1];
            card = row->unk414;
            packed = ((player << 31) & 0x80000000) | 0x44e0000;
            do {
                if (card->id == 0x1181 && card->unk0_21 == 0) {
                    if (func_ov020_021e04ec(packed | (card->id & 0xffff),
                            (u16)(card->copyLow + card->copyHigh * 2), 0) != 0) {
                        return 0;
                    }
                }
                i++;
                card++;
            } while (i < row->unk14);
        }
    }
    return 1;
}
