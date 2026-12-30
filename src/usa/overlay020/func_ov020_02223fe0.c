#include "../game/ov020_duel.h"

extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_02223fe0(int player, int unused, int copy) {
    int idx;
    Ov020Node *node;
    u32 next = Ov020_GetSlot((u8)copy, (u8)((u16)copy >> 8))->chain;

    if (next == 0) {
        return;
    }
    do {
        node = &data_ov020_0227fe14[next];
        next = node->next;
        if (node->kind < 6u && node->pair == 0x12e5) {
            idx = Ov020_FindInGrave(player, node->value);
            if (idx >= 0 && Ov020_CanSpecialSummonFromGrave(player, player, idx) &&
                    gOv020_Duel.players[player & 1].grave[idx].moveMarks != 0) {
                Ov020_AddToCardList(player, 14, idx);
            }
        }
    } while (next != 0);
}
