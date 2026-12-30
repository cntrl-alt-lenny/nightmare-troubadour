#include "../game/main_shared.h"
#include "../game/ov001_shared.h"
#include "game/deck_cards.h"

extern int func_02007bb4(int index);
extern int func_02007998(int index, int slot, NamedDeck *record);
extern int func_02011f10(const DeckCards *deck);

void func_ov001_02277300(void) {
    Ov001_022631e8 *work = &data_ov001_02277e48;
    int mask;
    int max;
    int j;
    int i;
    int count;

    for (i = 0; i < 2; i++) {
        mask = func_02007bb4(i);
        max = i == 0 ? 15 : 30;
        count = 0;
        for (j = 0; j < max; j++) {
            Ov001DeckSlot *slot = &work->unk19C[i][j];
            NamedDeck *record = &slot->recipe;

            if ((mask & (1 << j)) && func_02007998(i, j, record)) {
                slot->unk0_10 = func_02011f10(&record->deck);
                slot->unk0_0 = j;
                slot->unk0_8 = record->deck.sideCount != 0 ? 1 : 0;
                slot->unk0_9 = i;
                count++;
            } else {
                slot->unk0_0 = -1;
            }
        }
        work->unka35c[i] = count;
    }
}
