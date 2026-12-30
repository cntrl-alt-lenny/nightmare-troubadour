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
    u8 pad0[0xa18];
    int unkA18;
    u8 padA1C[8];
    int unkA24;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int kind, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_0222bd4c(int player, int card);

void func_ov020_0222d364(int unused, int player, int filter) {
    switch (data_ov020_0228204c.unkA24) {
    case 0:
        func_ov020_021b8a00(player, 0x114);
        data_ov020_0228204c.unkA24++;
        return;
    case 1:
        func_ov020_021b9ef0(player, 6, 0xfffe, filter);
        data_ov020_0228204c.unkA24++;
        return;
    case 2:
        func_ov020_0222bd4c(player, Ov020_GetChosenListCard()->id);
        data_ov020_0228204c.unkA18 = 0;
        return;
    }
}
