typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MemoryBlock {
    void *block;
    u32 group : 8;
    u32 next : 24;
} MemoryBlock;

typedef struct MemoryState {
    u8 pad0[0x18];
    int unk18;
    MemoryBlock unk1c[0x400];
    int unk201c[1];
} MemoryState;

extern MemoryState data_02094f64;

void func_02007564(void *block, int group) {
    MemoryBlock *entry;
    int i;
    MemoryState *state = &data_02094f64;

    for (i = 0; state->unk1c[i].block != 0; i++) {
    }
    entry = &state->unk1c[i];
    entry->block = block;
    entry->group = group;
    entry->next = state->unk201c[group];
    state->unk201c[group] = i;
    state->unk18++;
}
