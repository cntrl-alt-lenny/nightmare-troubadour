#include "../game/ov020_shared.h"

extern int Ov020_GetCopyCardId(int copy);

void func_ov020_0223e00c(int player, int copy, int choice, int option) {
    data_ov020_0227d460.player = player;
    data_ov020_0227d460.card = Ov020_GetCopyCardId(copy);
    data_ov020_0227d460.copy = copy;
    data_ov020_0227d460.unk12_2 = option;
    data_ov020_0227d460.position = 2;
    data_ov020_0227d460.unk12_1 = 0;
    data_ov020_0227d460.unk12_3 = 0;
    switch (choice) {
    case 0:
        data_ov020_0227d460.position = 1;
        break;
    case 1:
        data_ov020_0227d460.position = 0;
        break;
    case 2:
        data_ov020_0227d460.unk12_1 = 1;
        break;
    }
    data_ov020_0227d460.unk12_0 = 1;
    data_ov020_0227d460.count = 0;
    data_ov020_0227d460.phase = 0;
    data_ov020_0227d460.unk15 = 0;
    data_ov020_0227d460.unk16 = 0;
    data_ov020_0227d460.unk17 = 0;
}
