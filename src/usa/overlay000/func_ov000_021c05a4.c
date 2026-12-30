#include "../game/ov000_shared.h"

typedef unsigned char u8;

extern const u8 data_ov000_021c58b9[][2];

extern int func_ov000_021c0644(void);
extern int func_02012e50(void);
extern void func_ov000_021bde04(int, int, int);

int func_ov000_021c05a4(int *args) {
    int index = func_ov000_021c0644();

    if (args[1] == -1) {
        func_ov000_021bde04(data_ov000_021c58b8[index].unk0, data_ov000_021c58b9[index][0], func_02012e50());
    } else {
        func_ov000_021bde04(data_ov000_021c58b8[index].unk0, data_ov000_021c58b9[index][0], args[1]);
    }
    return 1;
}
