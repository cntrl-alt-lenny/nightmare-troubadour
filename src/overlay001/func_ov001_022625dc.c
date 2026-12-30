#include "game/main_shared.h"
#include "game/ov001_shared.h"

extern Ov001_022631e8 data_ov001_022631e8;
extern int func_02007cc0(int index);
extern int func_02007aa4(int index, int slot, DeckRecord *record);
extern int func_02012118(DeckRecordPart18 *deck);

void func_ov001_022625dc(void) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    int mask;
    int max;
    int j;
    int i;
    int count;

    for (i = 0; i < 2; i++) {
        mask = func_02007cc0(i);
        max = i == 0 ? 15 : 30;
        count = 0;
        for (j = 0; j < max; j++) {
            Ov001DeckSlot *slot = &work->unk19C_[i][j];
            DeckRecord *record = &slot->unk4;

            if ((mask & (1 << j)) && func_02007aa4(i, j, record)) {
                slot->unk0_10 = func_02012118(&record->unk18);
                slot->unk0_0 = j;
                slot->unk0_8 = record->unk18.unk4 != 0 ? 1 : 0;
                slot->unk0_9 = i;
                count++;
            } else {
                slot->unk0_0 = -1;
            }
        }
        work->unka35c[i] = count;
    }
}
