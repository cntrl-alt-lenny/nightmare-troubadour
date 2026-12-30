#include "../game/main_shared.h"
typedef unsigned char u8;

extern char *data_0206810c[];
extern u8 data_02060034[][16];

int func_02012c5c(int index) {
    char *name = data_0206810c[index];
    int id = (name[5] - '0') * 10 + (name[6] - '0');
    int i;
    int count = name[7] - '0';
    int last = 0;

    for (i = 0; i < 11; i++) {
        int value = data_02060030[id - 1].unk4[i];

        if (value != 0 && value != last) {
            last = value;
            if (--count == 0) {
                break;
            }
        }
    }
    if (i > 10) {
        i = 10;
    }
    return data_02060034[id - 1][i];
}
