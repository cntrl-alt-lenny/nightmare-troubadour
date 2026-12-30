#include "../game/ov020_card_tables.h"

typedef struct {
    AreaActionTest *test;
    int pad4[3];
} AreaActionTestColumn;

extern AreaActionTestColumn data_ov020_02279f44[];

int func_ov020_022299bc(int player, int card) {
    unsigned int i;

    for (i = 0; i < 11; i++) {
        if (card == gOv020_AreaActions[i].card) {
            return data_ov020_02279f44[i].test(player, card);
        }
    }
    return 0;
}
