typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x10];
    u32 deckCount;
    u8 pad14[0x284];
    Ov020CardWord deck[80];
    u8 pad3d8[0x3f4];
} Ov020Player;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} Unk_Player;

extern Ov020Player data_ov020_0228104c[];
extern Unk_Player data_ov020_0228105c[];

extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);

int func_ov020_021bf8c4(int player, u32 index, Ov020CardWord *out) {
    if (index < data_ov020_0228105c[player & 1].count) {
        Ov020CardWord *card = &data_ov020_0228104c[player & 1].deck[index];

        func_ov020_021be670(out, card);
        data_ov020_0228105c[player & 1].count--;
        if (index < data_ov020_0228105c[player & 1].count) {
            do {
                func_ov020_021be670(card, &data_ov020_0228104c[player & 1].deck[index + 1]);
                index++;
                card++;
            } while (index < data_ov020_0228104c[player & 1].deckCount);
        }
        return 1;
    }
    return 0;
}
