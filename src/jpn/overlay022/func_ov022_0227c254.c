#include "../game/main_shared.h"

typedef int BOOL;
typedef unsigned short u16;

extern BOOL CardText_Update(void);
extern void func_020289fc(void);

void func_ov022_0227c254(void) {
    if (!CardText_Update()) {
        return;
    }
    if (!(data_02093340.unk44 & 0x300)) {
        return;
    }
    func_020289fc();
}
