#include "../game/ov015_entry.h"
#include "../game/ov000_core.h"
#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"
#include "../game/main_shared.h"

extern Ov015Entry *func_ov015_0227b7b4(Ov015Entry *entries, int count);
extern u8 func_ov015_0227b84c(Ov015Entry *entry);
extern void func_ov015_0227b830(Ov015Entry *self, u32 value);
extern void func_0201329c(int id);
extern Main_020192dc *func_02012f6c(void);
extern void func_ov000_021c1d68(int value);

void func_ov015_02278754(void) {
    Ov015Work *work = &data_ov015_02281348;
    Ov015Entry *entry = func_ov015_0227b7b4(data_ov015_022822c4, data_ov015_02282348.unk490);
    int value;
    int found;

    if (entry == 0) {
        return;
    }
    func_ov015_0227b84c(entry);
    value = 0;
    func_ov015_0227b830(entry, 1);
    func_0201329c(10);
    found = func_02012f6c()->unk0;
    if (found != 0) {
        value = found;
    }
    func_ov000_021c1d68(value);
    func_ov000_021b439c(&work->unkF00);
}
