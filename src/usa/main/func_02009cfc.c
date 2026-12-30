#include "../game/main_shared.h"
extern Main_020192dc *func_0201911c(void);
extern int func_02009db4(void);
extern void func_02011d58(int arg0);
extern u32 func_0201872c(void);
extern unsigned int func_02018968(int index);
extern int func_02012e50(void);
extern void func_02011e40(int duelist, int duelType, int value);
extern void func_02018638(int duelist);

void func_02009cfc(int duelist) {
    int value = func_0201911c()->signed2;
    int duelType = func_0201911c()->signed7;

    if (func_02009db4()) {
        func_02011d58(duelType - 10);
    } else {
        if (value == -1) {
            if (func_0201872c()) {
                value = 13;
            } else {
                switch (func_02018968(0)) {
                case 1:
                    value = func_02012e50();
                    break;
                case 2:
                    value = func_02012e50() + 5;
                    break;
                }
            }
        }
        if (duelType == -1) {
            duelType = 0;
        }
        func_02011e40(duelist, duelType, value);
    }
    func_02018638(duelist);
}
