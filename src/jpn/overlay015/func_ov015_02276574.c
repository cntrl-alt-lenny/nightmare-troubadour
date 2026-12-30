#include "../game/ov015_entry.h"
#include "../game/ov000_core.h"
#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"
#include "../game/main_shared.h"

extern Ov015Entry *func_ov015_022795d4(Ov015Entry *entries, int count);
extern u8 func_ov015_0227966c(Ov015Entry *entry);
extern void func_ov015_02279650(Ov015Entry *self, u32 value);
extern void func_02013254(int id);
extern Main_020192dc *func_02012f24(void);
extern void func_ov000_021c1c6c(int value);

void func_ov015_02276574(void) {
    Ov015Work *work = &data_ov015_0227f108;
    Ov015Entry *entry = func_ov015_022795d4(data_ov015_02280084, data_ov015_02280108.unk490);
    int value;
    int found;

    if (entry == 0) {
        return;
    }
    func_ov015_0227966c(entry);
    value = 0;
    func_ov015_02279650(entry, 1);
    func_02013254(10);
    found = func_02012f24()->unk0;
    if (found != 0) {
        value = found;
    }
    func_ov000_021c1c6c(value);
    func_ov000_021b429c(&work->unkF00);
}
