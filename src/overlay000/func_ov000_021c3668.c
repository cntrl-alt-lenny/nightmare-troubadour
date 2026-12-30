#include "game/ov000_shared.h"

typedef int (*Handler)(Ov000_021c36e8 *entry);

extern Ov000State data_ov000_0225d1d4;
extern Ov000_021c36e8 *func_ov000_021c3e48(void);
extern Handler func_ov000_021c36e8(Ov000_021c36e8 *entry);
extern void func_ov000_021c3e64(int count);
extern void func_ov000_021c2848(void);
extern int func_ov000_021c33a0(void);

void func_ov000_021c3668(void) {
    Ov000State *script = &data_ov000_0225d1d4;
    Ov000_021c36e8 *entry;

    if (func_ov000_021c3e48() == 0) {
        return;
    }
    if (func_ov000_021c3e48()->unk0 != 0) {
        entry = func_ov000_021c3e48();
        if (func_ov000_021c36e8(entry)(entry)) {
            func_ov000_021c3e64(1);
            script->unk4 = 0;
        }
    }
    func_ov000_021c2848();
    func_ov000_021c33a0();
}
