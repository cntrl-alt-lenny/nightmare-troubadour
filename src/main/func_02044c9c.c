typedef unsigned int u32;

struct Unk02044c9c {
    u32 *unk0;
    u32 *unk4;
};

void func_02044c9c(struct Unk02044c9c *self, u32 value) {
    *self->unk0 = 0x40;
    *self->unk4 = value;
    self->unk0 = self->unk4 + 1;
    self->unk4 = self->unk0 + 1;
}
