#include <nitro/mi.h>
#include "game/ov008_shared.h"
#include "game/scene2d.h"

typedef struct SoundEntry SoundEntry;

extern int func_0202e214(u32 id, int frames);

int func_ov008_021b6d3c(Ov008_021b6980 *self) {
    MI_CpuClear32(&data_ov008_021b6f70, sizeof(data_ov008_021b6f70));
    self->state = 0;
    self->timer = 0;
    self->unk10 = -1;
    func_0202e214(0x8f00000, 0);
    Sound_PlayEffect(0x2e, -1, 0, 1);
    Sound_PlayEffect(0x2f, -1, 0, 1);
    return 1;
}
