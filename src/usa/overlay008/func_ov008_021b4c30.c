#include <nitro/mi.h>
#include "../game/ov008_shared.h"
#include "../game/scene2d.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef struct SoundEntry SoundEntry;

extern int func_0202de40(u32 id, int frames);

int func_ov008_021b4c30(Ov008_021b6980 *self) {
    MI_CpuClear32(&data_ov008_021b5254, sizeof(data_ov008_021b5254));
    self->state = 0;
    self->timer = 0;
    self->unk10 = -1;
    func_0202de40(0x8f00000, 0);
    func_0202d568(0x2e, -1, 0, 1);
    func_0202d568(0x2f, -1, 0, 1);
    return 1;
}
