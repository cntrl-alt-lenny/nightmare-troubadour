#include "../game/ov000_shared.h"

typedef unsigned char u8;

extern const u8 data_ov000_021c57bd[][2];

extern int func_ov000_021c0548(void);
extern int func_02012e08(void);
extern void func_ov000_021bdd08(int, int, int);

int func_ov000_021c04a8(int *args) {
    int index = func_ov000_021c0548();

    if (args[1] == -1) {
        func_ov000_021bdd08(data_ov000_021c57bc[index].unk0, data_ov000_021c57bd[index][0], func_02012e08());
    } else {
        func_ov000_021bdd08(data_ov000_021c57bc[index].unk0, data_ov000_021c57bd[index][0], args[1]);
    }
    return 1;
}
