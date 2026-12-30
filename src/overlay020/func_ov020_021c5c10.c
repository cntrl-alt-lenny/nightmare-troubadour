typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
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
extern int Card_IsToken(int id);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);

void func_ov020_021c5c10(const Ov020CardWord *card) {
    Ov020CardWord *dst;
    u32 *count;
    int player = card->copyLow & 1;

    count = &data_ov020_02281060[player].unk0;
    dst = &data_ov020_0228104c[player].unk414[*count];

    if (card->id == 0) {
        return;
    }
    if (Card_IsToken(card->id) != 0) {
        return;
    }
    func_ov020_021be670(dst, card);
    (*count)++;
}
