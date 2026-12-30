typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 17;
    u32 unk0_17 : 1;
    u32 unk0_18 : 1;
    u32 unk0_19 : 1;
    u32 unk0_20 : 1;
    u32 unk0_21 : 1;
    u32 unk0_22 : 10;
} Unk_Card;

extern Unk_Card *Ov020_GetCardWord(int player, int loc, int idx);
extern void func_ov020_021d52a4(int player, int handIndex, Unk_Card *card, int opposing);

void Ov020_DiscardHandCard(int player, int handIndex, int opposing) {
    func_ov020_021d52a4(player, handIndex, Ov020_GetCardWord(player, 0xb, handIndex), opposing);
}
