#include "game/ov020_shared.h"

extern Ov020Summon data_ov020_0227f840;
extern int func_ov020_021bdbe4(int copy);

void func_ov020_0224016c(int player, int copy, int choice, int option) {
    data_ov020_0227f840.player = player;
    data_ov020_0227f840.card = func_ov020_021bdbe4(copy);
    data_ov020_0227f840.copy = copy;
    data_ov020_0227f840.unk12_2 = option;
    data_ov020_0227f840.position = 2;
    data_ov020_0227f840.unk12_1 = 0;
    data_ov020_0227f840.unk12_3 = 0;
    switch (choice) {
    case 0:
        data_ov020_0227f840.position = 1;
        break;
    case 1:
        data_ov020_0227f840.position = 0;
        break;
    case 2:
        data_ov020_0227f840.unk12_1 = 1;
        break;
    }
    data_ov020_0227f840.unk12_0 = 1;
    data_ov020_0227f840.count = 0;
    data_ov020_0227f840.phase = 0;
    data_ov020_0227f840.unk15 = 0;
    data_ov020_0227f840.unk16 = 0;
    data_ov020_0227f840.unk17 = 0;
}
