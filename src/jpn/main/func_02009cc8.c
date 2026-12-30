#include "../game/main_shared.h"
extern Main_020192dc *func_020190d4(void);
extern int func_02009d80(void);
extern void func_02011d10(int arg0);
extern u32 func_020186e4(void);
extern unsigned int func_02018920(int index);
extern int func_02012e08(void);
extern void func_02011df8(int duelist, int duelType, int value);
extern void func_020185f0(int duelist);

void func_02009cc8(int duelist) {
    int value = func_020190d4()->unk18_2;
    int duelType = func_020190d4()->unk18_7;

    if (func_02009d80()) {
        func_02011d10(duelType - 10);
    } else {
        if (value == -1) {
            if (func_020186e4()) {
                value = 13;
            } else {
                switch (func_02018920(0)) {
                case 1:
                    value = func_02012e08();
                    break;
                case 2:
                    value = func_02012e08() + 5;
                    break;
                }
            }
        }
        if (duelType == -1) {
            duelType = 0;
        }
        func_02011df8(duelist, duelType, value);
    }
    func_020185f0(duelist);
}
