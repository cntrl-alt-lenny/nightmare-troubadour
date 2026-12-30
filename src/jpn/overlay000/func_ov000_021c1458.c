#include "../game/ov000_shared.h"

typedef int (*Handler)(Ov000_021c36e8 *entry);

extern Ov000_021c36e8 *func_ov000_021c1c38(void);
extern Handler func_ov000_021c14d8(Ov000_021c36e8 *entry);
extern void func_ov000_021c1c54(int count);
extern void func_ov000_021c06b8(void);
extern int func_ov000_021c1190(void);

void func_ov000_021c1458(void) {
    Ov000State *script = &data_ov000_02272024;
    Ov000_021c36e8 *entry;

    if (func_ov000_021c1c38() == 0) {
        return;
    }
    if (func_ov000_021c1c38()->unk0 != 0) {
        entry = func_ov000_021c1c38();
        if (func_ov000_021c14d8(entry)(entry)) {
            func_ov000_021c1c54(1);
            script->unk4 = 0;
        }
    }
    func_ov000_021c06b8();
    func_ov000_021c1190();
}
