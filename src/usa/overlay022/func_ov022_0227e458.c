#include "../game/main_shared.h"

typedef int BOOL;
typedef unsigned short u16;

extern BOOL CardText_Update(void);
extern void func_02028a3c(void);

void func_ov022_0227e458(void) {
    if (!CardText_Update()) {
        return;
    }
    if (!(data_020933a0.unk44 & 0x300)) {
        return;
    }
    func_02028a3c();
}
