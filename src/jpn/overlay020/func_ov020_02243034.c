#include "../game/ov020_turn_view.h"

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_02243100(int player, int card, int filter);
extern void Ov020_SetChosenListIndex(int index);
extern void Ov020_SetListSelectionOrder(int index, int order);

int func_ov020_02243034(int player, int card, int filter, int limit) {
    int chosen;
    int count = Ov020_CountListableCards(player, card, filter);

    for (chosen = 0; chosen < limit && chosen < count; chosen++) {
        int index = func_ov020_02243100(player, card, filter);
        if (index < 0) {
            break;
        }
        Ov020_SetChosenListIndex(index);
        Ov020_SetListSelectionOrder(index, chosen + 1);
    }
    data_ov020_0227f9cc.dialogResult = chosen;
    return chosen;
}
