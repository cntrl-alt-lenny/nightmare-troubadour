#include "../game/main_shared.h"
typedef struct {
    u16 unk0;
    char pad2[0x1a];
} UnkStruct_0206131c;

extern Main_02019a88 *func_02019880(void);
extern UnkStruct_0206131c data_020605f0[];

void func_02019000(int a) {
    Main_02019a88 *state = func_02019880();
    int i = a - 1;

    state->entries[i].unkc = data_020605f0[i].unk0;
}
