#include "game/ov020_duel.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020Node data_ov020_022821f4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

Ov020Node *func_ov020_021bc424(int player, int slot, int effectId) {
    u16 index = func_ov020_021ca8b8(player, slot)->unk12;

    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];

        index = node->next;
        if (node->kind < 6 && node->pair == effectId && node->parameter == 0) {
            return node;
        }
    }
    return 0;
}
