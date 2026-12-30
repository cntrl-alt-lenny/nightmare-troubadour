#include "../game/main_shared.h"
typedef unsigned char u8;

extern char *data_020680cc[];
extern u8 data_0205fff4[][16];

int func_02012c14(int index) {
    char *name = data_020680cc[index];
    int id = (name[5] - '0') * 10 + (name[6] - '0');
    int i;
    int count = name[7] - '0';
    int last = 0;

    for (i = 0; i < 11; i++) {
        int value = data_0205fff0[id - 1].unk4[i];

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
    return data_0205fff4[id - 1][i];
}
