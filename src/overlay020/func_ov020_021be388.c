typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    Unk_Card unk0;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0_0 : 2;
    u16 unk0_2 : 14;
} Unk_02281ff4;

typedef struct {
    u8 pad0[0x9ac];
    int unk9AC;
    int unk9B0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02281ff4 data_ov020_02281ff4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bbe28(void *dst, int size);
extern void func_ov020_021be670(void *dst, Unk_Card *card);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern u32 Card_GetType(int id);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);

void func_ov020_021be388(int player, int slot, Unk_Card *card, int active) {
    Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);
    u16 id = card->unk0_0;

    func_ov020_021bbe28(entry, sizeof(Unk_021ca8b8));
    func_ov020_021be670(entry, card);
    entry->unk4 = data_ov020_0228204c.unk9AC++;
    entry->unk8 = 0;
    entry->unkC = active;
    data_ov020_02281ff4[card->unk0_13 + card->unk0_22 * 2].unk0_0++;
    entry->unk10 = 0;
    func_ov020_021ca198(player, slot, 0, player != card->unk0_13);
    func_ov020_021ca198(player, slot, 0x13, active == 0);
    if (active != 0) {
        return;
    }
    if (Card_GetType(id) != 0x16) {
        return;
    }
    if (Ov020_CountActiveCards(0x1390) == 0) {
        return;
    }
    func_ov020_021bd774(player, slot, ((u8)(player == data_ov020_0228204c.unk9B0) << 4) | 1, 0x1390, 0);
}
