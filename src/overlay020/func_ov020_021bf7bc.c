typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern int func_ov020_021bf8c4(int player, int index, Unk_Card *card);
extern void func_ov020_021c6320(int player, Unk_Card *card);

void func_ov020_021bf7bc(int player) {
    Unk_Card card;

    if (func_ov020_021bf8c4(player, 0, &card) == 0) {
        return;
    }
    func_ov020_021c6320(player, &card);
}
