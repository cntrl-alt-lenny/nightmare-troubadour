#include "../game/main_shared.h"
typedef struct {
    u16 unk0;
    char pad2[0x1a];
} UnkStruct_0206131c;

extern Main_02019a88 *func_020198c8(void);
extern UnkStruct_0206131c data_02060630[];

void func_02019048(int a) {
    Main_02019a88 *state = func_020198c8();
    int i = a - 1;

    state->entries[i].unkc = data_02060630[i].unk0;
}
