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
    u8 pad0[0x18];
    u32 extraCount;
    u8 pad1c[0x3bc];
    Ov020CardWord extra[1];
    u8 pad3dc[0x3f0];
} Ov020Player;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} Unk_Player;

extern Ov020Player data_ov020_0228104c[];
extern Unk_Player data_ov020_02281064[];

int func_ov020_021bdde0(int player, int copy) {
    u32 i = 0;

    if (i < data_ov020_02281064[player & 1].count) {
        Ov020CardWord *card;
        Ov020Player *p;

        p = &data_ov020_0228104c[player & 1];
        card = p->extra;
        do {
            if (copy == card->copyLow + card->copyHigh * 2) {
                return i;
            }
            i++;
            card++;
        } while (i < p->extraCount);
    }
    return -1;
}
