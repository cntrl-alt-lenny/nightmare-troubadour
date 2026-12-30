typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xa08];
    int unka08;
    int unka0c;
    int unka10;
    u8 pada14[4];
    int unka18;
    u8 pada1c[4];
    int unka20;
    int unka24;
    u8 pada28[4];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);

void func_ov020_0222c098(int player, int area, int index, int action) {
    Ov020CardWord *playerEntry;
    Ov020CardWord *indexEntry;

    data_ov020_0228204c.unka2c = player;
    data_ov020_0228204c.unka30 = area;
    data_ov020_0228204c.unka34 = index;
    data_ov020_0228204c.unka20 = action;
    data_ov020_0228204c.unka18 = 1;
    data_ov020_0228204c.unka24 = 0;

    /* The original looks up each part of the card word separately. */
    data_ov020_0228204c.unka08 = Ov020_GetCardWord(player, area, index)->id;

    playerEntry = Ov020_GetCardWord(player, area, index);
    indexEntry = Ov020_GetCardWord(player, area, index);
    data_ov020_0228204c.unka0c = playerEntry->player + (indexEntry->index << 1);
    data_ov020_0228204c.unka10 = 0;
}
