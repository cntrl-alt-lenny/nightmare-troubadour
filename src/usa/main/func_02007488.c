#include "../game/memory.h"

void func_02007488(void *block, int group) {
    MemoryBlock *entry;
    int i;
    MemoryState *state = &data_020936a4;

    for (i = 0; state->unk1c[i].block != 0; i++) {
    }
    entry = &state->unk1c[i];
    entry->block = block;
    entry->group = group;
    entry->next = state->unk201c[group];
    state->unk201c[group] = i;
    state->unk18++;
}
