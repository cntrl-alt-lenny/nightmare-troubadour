#include "game/ov020_list.h"

typedef struct {
    void (*function)(int player, int card, int filter);
    unsigned int card;
} CardListHandler;

extern const CardListHandler data_ov020_0227e0c8[];
extern int func_ov020_0222225c(unsigned int card);

int Ov020_CountListableCards(int player, int card, int filter) {
    int handler = func_ov020_0222225c((u16)card);

    gOv020_CardList.count = 0;
    if (handler >= 0) {
        data_ov020_0227e0c8[handler].function(player, card, filter);
    }
    return gOv020_CardList.count;
}
