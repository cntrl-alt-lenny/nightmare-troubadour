typedef unsigned int u32;

struct Unk020470cc {
    u32 *unk0;
    u32 *unk4;
    u32 *unk8;
    u32 unkC;
    u32 unk10;
};

void func_02046464(struct Unk020470cc *self, u32 *buffer, u32 size) {
    self->unkC = size;
    self->unk8 = buffer;
    self->unk0 = buffer;
    self->unk4 = buffer + 1;
    self->unk10 = 0;
}
