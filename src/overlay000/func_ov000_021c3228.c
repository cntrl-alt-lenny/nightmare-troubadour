typedef struct {
    char pad0[4];
    int unk4;
} Ov000Unk;

extern int func_02007cd0(int index, int bit);

int func_ov000_021c3228(Ov000Unk *self) {
    return func_02007cd0(1, self->unk4 - 1) != 0;
}
