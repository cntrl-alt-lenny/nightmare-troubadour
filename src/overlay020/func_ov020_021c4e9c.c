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
extern Unk_021ca8b8 gOv020_SavedBattleSlots;
extern Unk_021ca8b8 gOv020_SavedTargetSlot;
extern Unk_0228104c gOv020_Duel;

extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Ov020_RemoveExtraDeckCardByWord(int player, const Ov020CardWord *card);
extern int Ov020_RemoveDeckCardByWord(int player, const Ov020CardWord *card);
extern int Ov020_RemoveLastGraveCardByWord(int player, Ov020CardWord *word);
extern void func_ov020_021bd4e8(Ov020CardWord *card);
extern int Ov020_RemoveRemovedCardByWord(int player, Ov020CardWord *word);
extern int Ov020_RemoveFromHand(int player, Ov020CardWord *word);
extern void func_ov020_021c4ff4(Unk_021ca8b8 *slot);
extern void Ov020_RemoveLinksFromSlot(int player, int slot);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

void func_ov020_021c4e9c(int player, int area, int index) {
    Ov020CardWord *word = Ov020_GetCardWord(player, area, index);
    int slot;

    switch (area) {
    case 12:
        Ov020_RemoveExtraDeckCardByWord(player, word);
        return;
    case 13:
        Ov020_RemoveDeckCardByWord(player, word);
        return;
    case 14:
        Ov020_RemoveLastGraveCardByWord(player, word);
        func_ov020_021bd4e8(word);
        return;
    case 15:
        Ov020_RemoveRemovedCardByWord(player, word);
        return;
    case 11:
        Ov020_RemoveFromHand(player, word);
        return;
    }
    slot = area + index;
    if (slot > 10) {
        func_ov020_021c4ff4(player == gOv020_Battle.player && area == gOv020_Battle.slot
                ? &gOv020_SavedBattleSlots : &gOv020_SavedTargetSlot);
    } else {
        Ov020_RemoveLinksFromSlot(player, slot);
        func_ov020_021c4ff4(Ov020_GetSlot(player, slot));
        gOv020_Duel.unkF9C &= ~(1 << (index + (area + (player << 4))));
    }
}
