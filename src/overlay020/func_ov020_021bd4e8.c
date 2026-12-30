#include "game/ov020_card_word.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Unk_022821f4;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_021bd4e8;

extern Unk_022821f4 data_ov020_022821f4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bd8d4(int index);

void func_ov020_021bd4e8(Ov020CardWord *record) {
    Unk_021bd4e8 *card = (Unk_021bd4e8 *)record;
    int player;
    int slot;
    int index;
    int next;
    int copy = card->unk0_22 * 2 + card->unk0_13;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot <= 10; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unk0 == 0x1368) {
                Unk_021ca8b8 *a = func_ov020_021ca8b8(player, slot);
                Unk_021ca8b8 *b = func_ov020_021ca8b8(player, slot);

                if (~((a->unk14 >> 1) & 1) & (b->unkC & ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                    index = func_ov020_021ca8b8(player, slot)->unk12;
                    while (index != 0) {
                        Unk_022821f4 *node = &data_ov020_022821f4[index];

                        next = node->unk6;
                        if (node->unk2 == 3 && node->unk0 == 0x1368 && node->unk4 == copy) {
                            func_ov020_021bd8d4(index);
                        }
                        index = next;
                    }
                }
            }
        }
    }
}
