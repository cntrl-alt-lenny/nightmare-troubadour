typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags) {
    func_ov020_02241118(player, card, faceUp, 2, sourceAndFlags);
}
