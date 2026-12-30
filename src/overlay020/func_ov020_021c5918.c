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
extern void func_ov020_021be64c(Ov020CardWord *a, Ov020CardWord *b);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);

#define PLAYER_AT(offset) ((UnkPlayer *)((char *)data_ov020_0228104c + (offset)))
#define COUNT_AT(offset) (((UnkCount *)((char *)data_ov020_02281060 + (offset)))->unk0)

void func_ov020_021c5918(int player, int copy) {
    Ov020CardWord *card;
    int i;
    UnkPlayer *row;
    int offset = (player & 1) * (int)sizeof(UnkPlayer);
    u32 count = data_ov020_02281060[player & 1].unk0;

    i = count - 1;
    if (i >= 0) {
        row = PLAYER_AT(offset);
        card = &row->unk414[i];
        do {
            if (copy == card->copyHigh * 2 + card->copyLow) {
                func_ov020_021be64c(&PLAYER_AT(offset)->unk414[i], &PLAYER_AT(offset)->unk414[count]);
                if (i < COUNT_AT(offset)) {
                    do {
                        func_ov020_021be670(&row->unk414[i], &data_ov020_0228104c[player & 1].unk414[i + 1]);
                        i++;
                    } while (i < data_ov020_0228104c[player & 1].unk14);
                }
                return;
            }
            card--;
            i--;
        } while (i >= 0);
    }
}
