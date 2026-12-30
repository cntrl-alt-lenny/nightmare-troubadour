#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_piles.h"

/* Searches from the end of the graveyard. Returns 0 if no card has the same word. */
int Ov020_RemoveLastGraveCardByWord(int player, Ov020CardWord *word) {
    int offset = (player & 1) * (int)sizeof(Ov020Player);
    /* Keep the byte offset for graveCount to match the indexed load. */
    u32 count = *(u32 *)((char *)gOv020_Duel_GraveCount + offset);
    int index = count - 1;

    if (index >= 0) {
        Ov020Player *row = (Ov020Player *)((char *)&DUEL + offset);
        Ov020CardWord *grave = row->grave;

        do {
            if (Ov020_CardWordsEqual(&grave[index], word) != 0) {
                return Ov020_RemoveGraveCardAt(player, index);
            }
            index--;
        } while (index >= 0);
    }
    return 0;
}
