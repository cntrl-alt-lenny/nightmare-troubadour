#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

extern Ov015State data_ov015_0226b4a8;
extern Ov015_02269924 data_ov015_02269924[];
extern void func_ov015_02266344(const char *path);

void func_ov015_02265148(void) {
    Ov015_02269924 *entry = &data_ov015_02269924[data_ov015_0226b4a8.unk494_0];

    func_ov015_02266344(entry->unk1AC);
}
