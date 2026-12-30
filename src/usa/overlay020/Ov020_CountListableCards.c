#include "../game/ov020_card_tables.h"
#include "../game/ov020_list.h"

extern int func_ov020_022200fc(unsigned int card);

int Ov020_CountListableCards(int player, int card, int filter) {
    int handler = func_ov020_022200fc((u16)card);

    gOv020_CardList.count = 0;
    if (handler >= 0) {
        data_ov020_0227bd24[handler].function(player, card, filter);
    }
    return gOv020_CardList.count;
}
