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
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

typedef struct {
    u8 pad0[0xf9c];
    u32 unkF9C;
} Unk_0228104c;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 data_ov020_0227f9c0;
extern Unk_021ca8b8 data_ov020_0227f9d8;
extern Unk_0228104c data_ov020_0228104c;

extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int func_ov020_021bf6f4(int player, const Ov020CardWord *card);
extern int func_ov020_021bf7fc(int player, const Ov020CardWord *card);
extern int func_ov020_021c5a20(int player, Ov020CardWord *word);
extern void func_ov020_021bd4e8(Ov020CardWord *card);
extern int func_ov020_021c552c(int player, Ov020CardWord *word);
extern int func_ov020_021c6234(int player, Ov020CardWord *word);
extern void func_ov020_021c4ff4(Unk_021ca8b8 *slot);
extern void func_ov020_021bd830(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

void func_ov020_021c4e9c(int player, int area, int index) {
    Ov020CardWord *word = Ov020_GetCardWord(player, area, index);
    int slot;

    switch (area) {
    case 12:
        func_ov020_021bf6f4(player, word);
        return;
    case 13:
        func_ov020_021bf7fc(player, word);
        return;
    case 14:
        func_ov020_021c5a20(player, word);
        func_ov020_021bd4e8(word);
        return;
    case 15:
        func_ov020_021c552c(player, word);
        return;
    case 11:
        func_ov020_021c6234(player, word);
        return;
    }
    slot = area + index;
    if (slot > 10) {
        func_ov020_021c4ff4(player == gOv020_Battle.player && area == gOv020_Battle.slot
                ? &data_ov020_0227f9c0 : &data_ov020_0227f9d8);
    } else {
        func_ov020_021bd830(player, slot);
        func_ov020_021c4ff4(func_ov020_021ca8b8(player, slot));
        data_ov020_0228104c.unkF9C &= ~(1 << (index + (area + (player << 4))));
    }
}
