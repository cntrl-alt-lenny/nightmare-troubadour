#include <nitro/shared_work.h>
#include "game/types.h"

typedef struct {
    char pad0[0x40];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u16 unk46;
} Unk02094c60;

typedef struct {
    char pad0[0xb40];
    u16 unkb40;
    u16 unkb42;
    u16 unkb44;
    u16 unkb46;
    u32 unkb48;
} SharedState;

extern Unk02094c60 data_02094c60;
extern SharedState gSharedState;

#define REG_KEYS (*(volatile u16 *)0x04000130)
#define KEY_MASK 0x2fff

void func_02005d1c(void) {
    SharedState *state = &gSharedState;
    u16 current;
    u16 previous;

    data_02094c60.unk40 = data_02094c60.unk42;
    data_02094c60.unk42 = ((REG_KEYS | KEYS_FROM_ARM7) ^ KEY_MASK) & KEY_MASK;
    current = data_02094c60.unk42;
    previous = data_02094c60.unk40;
    data_02094c60.unk44 = current & (current ^ previous);
    data_02094c60.unk46 = data_02094c60.unk44;
    if (current != previous) {
        state->unkb48 = 0;
        return;
    }
    state->unkb48++;
    if (state->unkb48 > 20) {
        state->unkb48 -= 6;
        state->unkb46 |= state->unkb42;
    }
}
