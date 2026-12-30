#include "game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019a88(void);
extern unsigned int func_02018b28(int index);

int func_02018e7c(int index) {
    unsigned int current;

    func_02019a88();
    current = func_02018b28(0);
    if (current != 0 && current == func_02018b28(index)) {
        return 1;
    }
    return 0;
}
