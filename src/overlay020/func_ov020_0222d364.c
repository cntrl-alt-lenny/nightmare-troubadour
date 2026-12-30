#include "game/ov020_card_word.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int kind, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_0222bd4c(int player, int card);

void func_ov020_0222d364(int unused, int player, int filter) {
    switch (data_ov020_0228204c.actionState) {
    case 0:
        func_ov020_021b8a00(player, 0x114);
        data_ov020_0228204c.actionState++;
        return;
    case 1:
        func_ov020_021b9ef0(player, 6, 0xfffe, filter);
        data_ov020_0228204c.actionState++;
        return;
    case 2:
        func_ov020_0222bd4c(player, Ov020_GetChosenListCard()->id);
        data_ov020_0228204c.selectionDone = 0;
        return;
    }
}
