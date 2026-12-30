#include "game/ov020_command.h"
#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0xf98];
    u32 unkf98;
} Unk_0228104c;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_0228104c data_ov020_0228104c;

void func_ov020_021cac64(void) {
    data_ov020_0228204c.unk9EC = 6;
    data_ov020_0228204c.unk9F0 = (gOv020_CommandQueue.current.a & 1) == 0;
    data_ov020_0228104c.unkf98 |= 1;
    gOv020_CommandQueue.active = 0;
}
