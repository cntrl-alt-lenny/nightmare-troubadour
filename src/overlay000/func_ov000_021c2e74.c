#include "game/ov000_shared.h"

extern Ov000State data_ov000_0225d1d4;
extern char *func_ov000_021c408c(int);
extern void func_ov000_021c0da0(char *);

int func_ov000_021c2e74(int *args) {
    func_ov000_021c0da0(func_ov000_021c408c(args[1]));
    data_ov000_0225d1d4.unk18_9 = args[2];
    return 1;
}
