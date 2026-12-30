#include "game/ov020_shared.h"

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

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_02281ff4 data_ov020_02281ff4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bbe28(void *dst, int size);
extern void func_ov020_021be670(void *dst, Ov020CardWord *card);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);

void func_ov020_021be508(int player, int slot, Ov020CardWord *record, int value, int active) {
    Unk_Card *card = (Unk_Card *)record;
    Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);

    func_ov020_021bbe28(entry, sizeof(Unk_021ca8b8));
    func_ov020_021be670(entry, (Ov020CardWord *)card);
    entry->unk4 = data_ov020_0228204c.unk9AC++;
    entry->unk8 = value;
    entry->unkC = active;
    data_ov020_02281ff4[card->unk0_13 + card->unk0_22 * 2].unk0_0++;
    func_ov020_021ca8b8(player, slot)->unk14 |= 0x100000;
    func_ov020_021ca198(player, slot, 0, player != card->unk0_13);
}
