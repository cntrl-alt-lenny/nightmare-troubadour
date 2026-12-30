#include "game/ov015_entry.h"
#include "game/ov000_shared.h"

extern Ov015State data_ov015_0226b4a8;

extern Ov015Entry *func_ov015_022647a0(Ov015Entry *entries, int count);
extern unsigned int func_ov015_02264838(Ov015Entry *entry);

int func_ov015_022646f4(void) {
    Ov015Entry *entry = func_ov015_022647a0(data_ov015_0226b424, data_ov015_0226b4a8.unk490);

    if (entry == 0) {
        return 0;
    }
    return func_ov015_02264838(entry);
}
