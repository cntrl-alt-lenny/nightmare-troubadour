#include "../game/ov015_entry.h"
#include "../game/ov000_shared.h"

extern Ov015Entry *func_ov015_022795d4(Ov015Entry *entries, int count);
extern u8 func_ov015_0227966c(Ov015Entry *entry);

int func_ov015_02279528(void) {
    Ov015Entry *entry = func_ov015_022795d4(data_ov015_02280084, data_ov015_02280108.unk490);

    if (entry == 0) {
        return 0;
    }
    return func_ov015_0227966c(entry);
}
