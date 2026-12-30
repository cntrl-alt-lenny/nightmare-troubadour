#include "../game/ov000_shared.h"

typedef int (*Handler)(Ov000_021c36e8 *entry);

extern Ov000_021c36e8 *func_ov000_021c1d34(void);
extern Handler func_ov000_021c15d4(Ov000_021c36e8 *entry);
extern void func_ov000_021c1d50(int count);
extern void func_ov000_021c07b4(void);
extern int func_ov000_021c128c(void);

void func_ov000_021c1554(void) {
    Ov000State *script = &data_ov000_02274204;
    Ov000_021c36e8 *entry;

    if (func_ov000_021c1d34() == 0) {
        return;
    }
    if (func_ov000_021c1d34()->unk0 != 0) {
        entry = func_ov000_021c1d34();
        if (func_ov000_021c15d4(entry)(entry)) {
            func_ov000_021c1d50(1);
            script->unk4 = 0;
        }
    }
    func_ov000_021c07b4();
    func_ov000_021c128c();
}
